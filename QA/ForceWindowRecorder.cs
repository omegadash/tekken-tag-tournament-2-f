// Windows QA only. Capture this process's client area, never the desktop.
// No audio device is opened. Use a private per-run folder for all output.
using System;
using System.Diagnostics;
using System.IO;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
using System.Threading;

public sealed class ForceWindowRecorder : IDisposable
{
    [StructLayout(LayoutKind.Sequential)]
    struct Header {
        public int size, width, height;
        public ushort planes, bits;
        public int compression, imageSize, x, y, used, important;
    }
    [StructLayout(LayoutKind.Sequential)]
    struct Rect { public int left, top, width, height; }
    [DllImport("user32.dll")] static extern bool GetClientRect(IntPtr w, out Rect r);
    [DllImport("user32.dll")] static extern bool PrintWindow(IntPtr w, IntPtr dc, uint flags);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr w, out uint pid);
    [DllImport("gdi32.dll")] static extern IntPtr CreateCompatibleDC(IntPtr dc);
    [DllImport("gdi32.dll")] static extern IntPtr SelectObject(IntPtr dc, IntPtr bmp);
    [DllImport("gdi32.dll")] static extern bool DeleteDC(IntPtr dc);
    [DllImport("gdi32.dll")] static extern bool DeleteObject(IntPtr bmp);
    [DllImport("gdi32.dll")] static extern bool GdiFlush();
    [DllImport("gdi32.dll")] static extern IntPtr CreateDIBSection(IntPtr dc, ref Header h,
        uint usage, out IntPtr data, IntPtr section, uint offset);

    readonly Thread worker;
    readonly ManualResetEvent stop = new ManualResetEvent(false);
    readonly ManualResetEvent captured = new ManualResetEvent(false);
    Exception failure;
    const int fps = 30;
    public int Frames { get; private set; }

    public ForceWindowRecorder(Process game, string encoder, string folder, int seconds)
    {
        game.Refresh();
        IntPtr window = game.MainWindowHandle;
        int pid = game.Id;
        worker = new Thread(() => {
            try { Capture(window,pid,encoder,folder,seconds); }
            catch (Exception e) { failure = e; }
            finally { captured.Set(); }
        });
        worker.IsBackground = true;
        worker.Start();
    }

    void Capture(IntPtr window, int pid, string encoder, string folder, int seconds)
    {
        Rect r;
        if (window == IntPtr.Zero || !GetClientRect(window,out r) || r.width < 2 || r.height < 2)
            throw new InvalidOperationException("No game client area.");
        var h = new Header { size = Marshal.SizeOf(typeof(Header)), width = r.width,
            height = -r.height, planes = 1, bits = 32 };
        IntPtr dc = CreateCompatibleDC(IntPtr.Zero), bmp = IntPtr.Zero, old = IntPtr.Zero;
        try {
            IntPtr pixels;
            bmp = CreateDIBSection(dc, ref h, 0, out pixels, IntPtr.Zero, 0);
            if (dc == IntPtr.Zero || bmp == IntPtr.Zero || pixels == IntPtr.Zero)
                throw new InvalidOperationException("Cannot allocate capture surface.");
            old = SelectObject(dc,bmp);
            // Write a seekable private scratch stream. Synchronous writes
            // to an encoder's small stdin pipe can stall the game window.
            string path = Path.Combine(folder,"capture.mjpeg");
            using (var file = new FileStream(path,FileMode.CreateNew,FileAccess.Write,FileShare.Read,1048576))
            using (var bitmap = new Bitmap(r.width,r.height,r.width*4,PixelFormat.Format32bppRgb,pixels))
            using (var jpeg = new MemoryStream(384000))
            using (var quality = new EncoderParameters(1))
            using (var ticks = new StreamWriter(Path.Combine(folder,"replay.csv"))) {
                quality.Param[0] = new EncoderParameter(System.Drawing.Imaging.Encoder.Quality,91L);
                var codec = Array.Find(ImageCodecInfo.GetImageEncoders(),x=>x.FormatID==ImageFormat.Jpeg.Guid);
                var timer = Stopwatch.StartNew();
                ticks.WriteLine("index,elapsed_ms,utc_ms");
                while (Frames < seconds*fps) {
                    int delay = (int)(Frames*1000L/fps - timer.ElapsedMilliseconds);
                    if (stop.WaitOne(Math.Max(0,delay))) break;
                    uint current;
                    Rect now;
                    if (GetWindowThreadProcessId(window,out current)==0 || current!=pid ||
                        !GetClientRect(window,out now) || now.width!=r.width || now.height!=r.height)
                        throw new InvalidOperationException("The game window changed.");
                    if (!PrintWindow(window,dc,3)) throw new IOException("Game frame capture failed.");
                    GdiFlush();
                    long at = timer.ElapsedMilliseconds;
                    long utc = DateTimeOffset.UtcNow.ToUnixTimeMilliseconds();
                    // A delayed sample cannot stand in for the preceding
                    // frames. Hold the last completed image during stalls.
                    int due = Math.Min(seconds*fps,(int)(at*fps/1000));
                    if (Frames > 0)
                        while (Frames < due) { jpeg.WriteTo(file); ++Frames; }
                    if (Frames >= seconds*fps) break;
                    ticks.WriteLine(Frames + "," + at + "," + utc);
                    jpeg.SetLength(0);
                    bitmap.Save(jpeg,codec,quality);
                    jpeg.WriteTo(file);
                    ++Frames;
                }
            }
            captured.Set();
            if (Frames==0) throw new IOException("No frames received.");
            var info = new ProcessStartInfo(encoder) {
                WorkingDirectory = folder, UseShellExecute = false, CreateNoWindow = true,
                RedirectStandardError = true,
                Arguments = "-nostdin -hide_banner -loglevel error -n -f mjpeg -framerate 30 -i capture.mjpeg -an " +
                    "-filter_threads 1 -vf scale=1280:720:flags=bicubic,setsar=1 " +
                    "-c:v libx264 -threads 3 -preset veryfast -crf 17 -pix_fmt yuv420p -movflags +faststart replay.mp4"
            };
            using (Process proc = Process.Start(info)) {
                var errors = proc.StandardError.ReadToEndAsync();
                if (!proc.WaitForExit(180000)) { proc.Kill(); throw new TimeoutException("Video encoder did not close."); }
                if (proc.ExitCode!=0) throw new IOException("Encoder error. " + errors.Result);
            }
            File.Delete(path); // Only the scratch file created by CreateNew in this run.
        } finally {
            if (old!=IntPtr.Zero) SelectObject(dc,old);
            if (bmp!=IntPtr.Zero) DeleteObject(bmp);
            if (dc!=IntPtr.Zero) DeleteDC(dc);
        }
    }

    // Release the game as soon as sampling ends. Encoding must not
    // extend the observation window or add actions to the trace.
    public void StopCapture()
    {
        stop.Set();
        if (!captured.WaitOne(15000)) throw new TimeoutException("Capture did not stop.");
    }

    public void Dispose()
    {
        stop.Set();
        if (!worker.Join(190000)) throw new TimeoutException("Capture thread did not close.");
        stop.Dispose();
        captured.Dispose();
        if (failure!=null) throw new IOException("Recording failed. " + failure.Message,failure);
    }
}
