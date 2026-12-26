#requires -Version 7.4
# Offline input replay. Each invocation keeps its own copy, profile, pad, log and trace.
param(
    [ValidateSet('Gate','Clear','Transfer','Run','Observe','Jab','ForwardJab')] [string]$Goal = 'Gate',
    [ValidateRange(30,3600)] [int]$TimeoutSec = 180,
    [ValidateRange(1,5)] [int]$Stages = 4,
    [string]$GameDir = 'C:\Codex\M12-New-PC\Game',
    [switch]$WithKeys,
    [switch]$CameraTrace,
    [switch]$Sustained,
    [switch]$Xiaoyu,
    [switch]$GateBoss,
    [ValidateSet(2,3)] [int]$RankPair,
    [ValidateSet('RIGHT','LEFT','NEUTRAL','UP','DOWN')] [string]$ObserveInput = 'RIGHT',
    [ValidateRange(0,4)] [int]$Chapter = 0,
    [switch]$Capture
)
$ErrorActionPreference = 'Stop'
if ($ObserveInput -ne 'RIGHT' -and ($Goal -ne 'Observe' -or ($Chapter -lt 2 -and !$GateBoss))) {
    throw 'Non-forward replays need an immediate encounter in Observe'
}
if ($Sustained -and ($Goal -ne 'Observe' -or $GateBoss -or $Chapter -eq 4 -or $ObserveInput -in 'UP','DOWN')) {
    throw 'Sustained needs an Observe soldier encounter and a held direction or neutral'
}
if ($GateBoss -and ($Chapter -eq 4 -or $Goal -ne 'Observe')) { throw 'GateBoss needs Observe on 0 to 3' }
if ($RankPair -and ($GateBoss -or !$Xiaoyu -or $Goal -ne 'Observe' -or
                    ($Chapter -ne 3 -and !($Chapter -eq 2 -and $RankPair -eq 3)))) {
    throw 'RankPair needs Observe -Xiaoyu with chapter 2 rank 3 or chapter 3 rank 2 or 3, without GateBoss'
}
if (($Chapter -or $GateBoss) -and (!$Xiaoyu -or $Goal -notin 'Observe','ForwardJab','Jab')) {
    throw 'Chapter selection is limited to isolated Xiaoyu opening replays'
}
if ($Chapter -eq 4 -and !$WithKeys) { throw 'The Doctor replay needs -WithKeys' }
if ($WithKeys -and $Goal -eq 'Run') { $Stages = 5 }
if (!$WithKeys -and $Stages -eq 5) { throw 'Underground needs -WithKeys in the test profile' }
$play = (Resolve-Path "$PSScriptRoot\..\Play").Path
$image = (Resolve-Path "$GameDir\tekken.img").Path
$tag = 'CF' + [guid]::NewGuid().ToString('N').Substring(0,8)
$dir = (New-Item -ItemType Directory -Path "$PSScriptRoot\$(Get-Date -Format yyyyMMdd-HHmmss)-$tag").FullName
$exe = "$dir\$tag.exe"
$log = "$dir\game.log"
$trace = "$dir\gameplay.jsonl"
$pad = "$dir\pad_inject$tag.txt"
New-Item -ItemType Directory -Path "$dir\profile" | Out-Null
Copy-Item -LiteralPath "$play\ClassicForce.exe" -Destination $exe
Copy-Item -Path "$play\*.dll","$play\*.ini" -Destination $dir
$startKeys = if ($WithKeys) { 3 } else { 0 }
(Get-Content -LiteralPath "$dir\tekken-force.ini" -Raw) -replace '(?m)^Progress=\d+', "Progress=$startKeys" |
    Set-Content -LiteralPath "$dir\tekken-force.ini" -Encoding ascii
Write-Output "QA folder $dir"
Write-Output "Build $((Get-FileHash -LiteralPath $exe).Hash)"

if ($Capture -and !('ClassicForceShot' -as [type])) {
    Add-Type -AssemblyName System.Drawing
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class ClassicForceShot {
    [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr w,IntPtr dc,int flags);
    [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr w,out System.Drawing.Rectangle r);
}
'@ -ReferencedAssemblies System.Drawing.Primitives
}
function Save-GameFrame([string]$Name) {
    if (!$Capture -or $game.HasExited) { return }
    $game.Refresh()
    $window = $game.MainWindowHandle
    $rect = [Drawing.Rectangle]::Empty
    if (!$window -or ![ClassicForceShot]::GetClientRect($window,[ref]$rect) -or $rect.Width -lt 1) { return }
    $bitmap = [Drawing.Bitmap]::new($rect.Width,$rect.Height)
    try {
        $graphics = [Drawing.Graphics]::FromImage($bitmap)
        try {
            $dc = $graphics.GetHdc()
            try { $captured = [ClassicForceShot]::PrintWindow($window,$dc,3) }
            finally { $graphics.ReleaseHdc($dc) }
        } finally { $graphics.Dispose() }
        if ($captured) { $bitmap.Save("$dir\$Name.png",[Drawing.Imaging.ImageFormat]::Png) }
    } finally { $bitmap.Dispose() }
}

function Send-GamePad([string[]]$Commands) {
    if (Test-Path -LiteralPath $pad) { throw "Unconsumed pad file $pad" }
    Set-Content -LiteralPath "$pad.tmp" -Value $Commands -Encoding ascii
    Move-Item -LiteralPath "$pad.tmp" -Destination $pad
}

# Skip both a partial line at the beginning and the record currently being written.
function Read-LatestTick {
    $stream = [IO.File]::Open($trace,'Open','Read','ReadWrite')
    try {
        $size = [int][Math]::Min(32768L,$stream.Length)
        $stream.Position = $stream.Length - $size
        $buffer = [byte[]]::new($size)
        $read = $stream.Read($buffer,0,$size)
        $lines = [Text.Encoding]::UTF8.GetString($buffer,0,$read).Split([char]10)
        if ($lines.Length -ge 3) { ConvertFrom-Json -InputObject $lines[-2] }
    } finally { $stream.Dispose() }
}

# The first press opens the title screen. Confirm the offline profile and the
# first menu entry, then let the native selection helper handle the TAG window.
$settings = @{
    LOCALAPPDATA = "$dir\profile"
    TTT2_SAVE_ROOT = "$dir\profile\TTT2Recomp\saves"
    TTT2_VFS_ROOT = (Split-Path -Parent $image)
    TTT2_SETTINGS_INI = "$dir\settings.ini"
    TTT2_TF_CONFIG = "$dir\tekken-force.ini"
    TTT2_INSTANCE = $tag
    TTT2_GPU_HW = '1'
    TTT2_FBDUMP = '0'
    TTT2_AUTO_SIGNIN = '0'
    TTT2_TF_AUTOUSER = '0'
    TTT2_TF_SELDIAG = '1'
    TTT2_TF_QA_CHAPTER = [string]$Chapter
    TTT2_TF_QA_GATE = [string][int]$GateBoss.IsPresent
    TTT2_TF_QA_RANK_PAIR = [string]$RankPair
    TTT2_TF_DIAG = '1'
    TTT2_TF_GAMEPLAY_TRACE = $trace
    TTT2_INPUT_SCRIPT_ONLY = '1'
    TTT2_INPUT_SCRIPT = '8500:START:120,10500:A:120,12000:A:100,13200:A:100,14400:A:100,15600:A:100,16800:A:100,18000:A:100'
}
if ($Xiaoyu) { $settings.TTT2_TF_QA_XIAOYU = "1" }
if ($CameraTrace) { $settings.TTT2_TF_CAMERA_TRACE = "$dir\camera.jsonl" }
$game = Start-Process -FilePath $exe -WorkingDirectory $dir -Environment $settings -WindowStyle Hidden -PassThru -ArgumentList '--tekken-force',('"{0}"' -f $image) -RedirectStandardError $log -RedirectStandardOutput "$dir\game.out"
$clock = [Diagnostics.Stopwatch]::StartNew()
$reader = $null
$passed = $false
try {
    $selection = 0
    $nextMenuPress = 30000
    $lastTick = -1
    $lastState = ''
    $firstArena = $null
    $awaitingArena = $null
    $clears = 0
    $attacks = 0
    $sawGo = $false
    $observeStart = $null
    $holdQueued = $false
    # Observation length is in guest ticks. A slow load or render can
    # exhaust a fixed wall-clock hold before the final comparison tick.
    $observeHoldMs = if ($Sustained) { $TimeoutSec * 1000 } else { 60000 }
    while ($clock.Elapsed.TotalSeconds -lt $TimeoutSec) {
        Start-Sleep -Milliseconds 75
        if ($game.HasExited) { throw "Guest exited with code $($game.ExitCode). See $log" }
        if (!$reader) {
            if (!(Test-Path -LiteralPath $log)) { continue }
            $reader = [IO.StreamReader]::new([IO.File]::Open($log,'Open','Read','ReadWrite'))
        }
        while ($null -ne ($line = $reader.ReadLine())) {
            if ($line -match '^\[tf-(select|stage|run|pace)\]') { Write-Output $line }
            if ($line -match '^\[tf-select\] phase (\d+)') {
                $selection = [int]$Matches[1]
                $nextMenuPress = $clock.ElapsedMilliseconds + 750
            }
        }
        if ((Test-Path -LiteralPath $pad) -and $null -eq $observeStart) { continue }
        # Queue the long hold during the stage load. Immediate waves and
        # the Doctor should see the same input on their first tick as Expanded.
        if ($Goal -eq 'Observe' -and $selection -eq 6 -and !$holdQueued) {
            if ($ObserveInput -in 'LEFT','RIGHT') { Send-GamePad "$ObserveInput $observeHoldMs 0" }
            $holdQueued = $true
        }
        if (!(Test-Path -LiteralPath $trace)) {
            if ($clock.ElapsedMilliseconds -ge $nextMenuPress) {
                if ($selection -eq 0) { Send-GamePad @('START 150 1200','A 140 900','A 140 600') }
                elseif ($selection -in 2,3) { Send-GamePad 'A 140 150' }
                $nextMenuPress = $clock.ElapsedMilliseconds + 3500
            }
            continue
        }
        $r = Read-LatestTick
        if (!$r -or $lastTick -eq $r.tick) { continue }
        $lastTick = $r.tick
        if ($null -eq $firstArena) { $firstArena = $r.arena }
        if ($null -ne $awaitingArena) {
            if ($r.arena -eq $awaitingArena) { continue }
            $awaitingArena = $null
            if ($Goal -eq 'Transfer' -and $r.arena -ne $firstArena -and $r.hp -gt 0) { $passed = $true }
        }
        $state = "$($r.arena)-$($r.wave)-$($r.phase)"
        if ($lastState -ne $state) {
            Write-Output "tick=$($r.tick) arena=$($r.arena) wave=$($r.wave) phase=$($r.phase) hp=$($r.hp) score=$($r.score) scroll=$($r.scroll) clock=$($r.frames)"
            $lastState = $state
            Start-Sleep -Milliseconds 100
            Save-GameFrame "tick-$lastTick-$state"
        }
        if ($Goal -in 'Observe','Jab','ForwardJab') {
            # Observe holds one input. The jab cases add repeated LP either
            # with or without forward after the opening walk.
            if ($null -eq $observeStart) {
                if ($RankPair) {
                    $gate = if ($Chapter -eq 2) { 15360 } elseif ($RankPair -eq 2) { 8192 } else { 16384 }
                    if ($r.chapter -ne $Chapter -or $r.boss -or $r.scroll -ne $gate) {
                        throw "Expected chapter $Chapter rank $RankPair pair at scroll $gate"
                    }
                    foreach ($slot in 0,3) {
                        $soldier = $r.enemies[$slot]
                        if (!$soldier.live -or $soldier.hp -le 0 -or $soldier.rank -ne $RankPair) {
                            throw "Missing rank $RankPair soldier in slot $slot"
                        }
                    }
                    Write-Output "Rank $RankPair pair at scroll $gate"
                }
                # Give first-use shader compilation time to settle before
                # scheduling any short, wall-clock controller gestures.
                if ($Goal -ne 'Observe') {
                    Start-Sleep -Milliseconds 1800
                    $r = Read-LatestTick
                    if (!$r) { continue }
                }
                $observeStart = $r.tick
                if ($Goal -eq 'ForwardJab') {
                    Send-GamePad (@('RIGHT 900 0') + @('RIGHT+X 65 0','RIGHT 135 0') * 65)
                } elseif ($Goal -eq 'Jab') {
                    Send-GamePad (@('RIGHT 920 0') + @('X 65 180') * 60)
                } elseif ($ObserveInput -in 'UP','DOWN') {
                    # Allow the stage load's last queued controller poll to
                    # finish before pressing for up to eight 60 Hz frames.
                    do {
                        Start-Sleep -Milliseconds 30
                        $sample = Read-LatestTick
                    } while ($sample -and $sample.tick -lt $observeStart + 15 -and
                             !$game.HasExited -and $clock.Elapsed.TotalSeconds -lt $TimeoutSec)
                    if (!$sample) { throw 'Missing initial movement sample' }
                    $observeStart = $sample.tick
                    Send-GamePad "$ObserveInput 125 0"
                } elseif (!$holdQueued -and $ObserveInput -ne 'NEUTRAL') {
                    $hold = if ($Sustained) { $observeHoldMs } else { 30000 }
                    Send-GamePad "$ObserveInput $hold 0"
                }
            }
            if ($ObserveInput -in 'UP','DOWN' -and $r.tick - $observeStart -ge 35) {
                $signed = if ($ObserveInput -eq 'UP') { $r.depth } else { -$r.depth }
                if ($signed -lt 500 -or $signed -gt 950) { throw "Unexpected step depth $signed" }
                Write-Output "Step depth $signed"
                $passed = $true
                break
            }
            # Observation measures the first KO. It does not assert a campaign clear.
            $observationTicks = if ($Sustained) { 1200 } else { 505 }
            if ($r.phase -eq 3 -or $r.tick - $observeStart -ge $observationTicks) {
                if ($GateBoss -and !$r.boss) { throw 'Expected a gate boss' }
                if ($r.chapter -ne $Chapter) { throw 'Wrong replay chapter' }
                if ($r.wave -lt 2) { throw 'Did not reach the first encounter' }
                if ($Goal -in 'Jab','ForwardJab' -and !$r.score) { throw 'No jab contact' }
                if ($r.phase -eq 3 -and !$Sustained) { throw 'Defeat in opening observation' }
                if ($Sustained) { Write-Output "Observation ended at tick $($r.tick) hp=$($r.hp)" }
                $passed = $true
                break
            }
            continue
        }
        if ($r.phase -eq 3) { throw "Defeat on arena $($r.arena), wave $($r.wave). See $log" }
        if ($r.phase -eq 2) {
            if (!$r.ready -and ($r.chapter -lt 3 -or ($WithKeys -and $r.chapter -eq 3))) { continue }
            if (!$r.ready) {
                if ($null -eq $r.resultTicks) { Start-Sleep -Milliseconds 2300 }
                elseif ($r.resultTicks -lt 120) { continue }
            }
            Start-Sleep -Milliseconds 150
            Save-GameFrame "result-$($r.chapter)"
            $clears++
            if ($Goal -eq 'Clear' -or ($Goal -eq 'Run' -and $clears -ge $Stages)) { $passed = $true }
            if ($passed) { break }
            $awaitingArena = $r.arena
            Start-Sleep -Milliseconds 200
            Send-GamePad 'A 150 180'
            continue
        }
        if ($passed) { break }
        if ($r.phase -eq 1) {
            $sawGo = $true
            Send-GamePad 'RB+RIGHT 480 0'
            Start-Sleep -Milliseconds 470
            continue
        }
        if ($Goal -eq 'Gate' -and $sawGo -and $r.phase -eq 0 -and $r.hp -gt 0 -and $r.score -gt 0 -and $r.wave -ge 3) { $passed = $true }
        if ($passed) { break }
        if ($r.down) {
            Send-GamePad @('A 110 60','A 110 60')
            Start-Sleep -Milliseconds 320
            continue
        }
        $enemy = $null
        if ($r.target -ge 0) { $enemy = $r.enemies[$r.target] }
        if (!$enemy.live -or !$enemy.hp) {
            $enemy = $r.enemies | Where-Object { $_.live -and $_.hp } | Sort-Object range | Select-Object -First 1
        }
        if (!$enemy) {
            if (!$r.wait -and !$r.boss) {
                Send-GamePad 'RIGHT 340 0'
                Start-Sleep -Milliseconds 290
            }
            continue
        }
        $toward = if ($enemy.along -lt 0) { 'LEFT' } else { 'RIGHT' }
        if ($r.free) {
            Send-GamePad 'RB 100 60'
            Start-Sleep -Milliseconds 150
        } elseif ($Goal -eq 'Run' -and $r.target -lt 0) {
            # Let the current move recover. Repeated queued attacks after a
            # KO can prevent a neutral frame and leave the new target unset.
            Start-Sleep -Milliseconds 90
        } elseif ($enemy.range -gt 1950) {
            Send-GamePad "$toward 270 10"
            Start-Sleep -Milliseconds 245
        } else {
            $attacks++
            if ($attacks -eq 1) { Save-GameFrame 'contact' }
            # Jun's neutral 3+4 covers two close opponents. Avoid feeding
            # a forward transition into it during an incoming string.
            if ($Goal -eq 'Run' -and !$Xiaoyu -and $enemy.range -lt 1575 -and $attacks % 5) {
                Send-GamePad @('A+B 100 110','A+B 100 110')
                Start-Sleep -Milliseconds 395
            } elseif ($attacks % 3 -eq 1) {
                Send-GamePad @("$toward 105 15",'A+B 120 310')
                Start-Sleep -Milliseconds 520
            } else {
                Send-GamePad @('X 95 115','X 95 105')
                Start-Sleep -Milliseconds 380
            }
        }
    }
    if (!$passed) { throw "Timed out after $TimeoutSec seconds waiting for $Goal. See $log" }
    if ($Goal -eq 'Run' -and $Stages -ge 4) {
        $progress = if ($WithKeys) { 4 } else { 1 }
        if (!(Select-String -Path "$dir\tekken-force.ini" -Pattern "^Progress=$progress$" -Quiet)) {
            throw "Expected saved Progress=$progress"
        }
    }
    Write-Output "PASS $Goal after $([int]$clock.Elapsed.TotalSeconds)s"
} finally {
    if ($reader) { $reader.Dispose() }
    if (!$game.HasExited) {
        try { Save-GameFrame 'end' }
        finally {
            $null = $game.CloseMainWindow()
            if (!$game.WaitForExit(5000)) { $game.Kill() }
        }
    }
}
