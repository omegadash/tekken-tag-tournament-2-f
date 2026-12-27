#requires -Version 7.4
# Offline input replay. Each invocation keeps its own copy, profile, pad, log and trace.
param(
    [ValidateSet('Gate','Clear','Transfer','Run','Observe','Jab','ForwardJab','Throw')] [string]$Goal = 'Gate',
    [ValidateRange(30,3600)] [int]$TimeoutSec = 180,
    [ValidateRange(1,5)] [int]$Stages = 4,
    [string]$GameDir = 'C:\Codex\M12-New-PC\Game',
    [switch]$WithKeys,
    [ValidateSet('Easy','Normal','Hard','VeryHard')] [string]$Difficulty = 'Normal',
    [ValidateSet('LEFT','RIGHT','UP','DOWN')] [string]$RosterStep,
    [string]$ResumeFrom,
    [switch]$AllowBuildChange,
    [ValidateRange(0,20)] [int]$RetryLimit = 0,
    [switch]$CameraTrace,
    [switch]$Sustained,
    [switch]$MoveProbe,
    [switch]$ControlProbe,
    [switch]$Xiaoyu,
    [switch]$GateBoss,
    [ValidateSet(2,3)] [int]$RankPair,
    [ValidateSet('RIGHT','LEFT','NEUTRAL','UP','DOWN')] [string]$ObserveInput = 'RIGHT',
    [ValidateRange(0,4)] [int]$Chapter = 0,
    [switch]$Capture,
    [string]$RecordWith,
    [ValidateRange(1,1800)] [int]$RecordSeconds = 45,
    [ValidateRange(0,4)] [int]$RecordChapter = 0
)
$ErrorActionPreference = 'Stop'
$recorder = $null
if ($RecordWith) {
    $RecordWith = (Get-Command $RecordWith -CommandType Application -ErrorAction Stop).Source
    if (!('ForceWindowRecorder' -as [type])) {
        $refs = @((Get-ChildItem "$PSHOME\ref\*.dll").FullName)
        $refs += @(Get-ChildItem $PSHOME -File -Filter 'System.Private.Windows.*.dll' | ForEach-Object FullName)
        $refs += "$PSHOME\System.Drawing.Common.dll"
        Add-Type -Path "$PSScriptRoot\ForceWindowRecorder.cs" -ReferencedAssemblies $refs
    }
    if (!$PSBoundParameters.ContainsKey('RecordChapter')) { $RecordChapter = $Chapter }
}
if ($RosterStep -and ($Xiaoyu -or $Goal -ne 'Observe')) { throw 'RosterStep needs a normal roster Observe start' }
$menuProbe = $Difficulty -ne 'Normal' -or $RosterStep
$levelIndex = @{ Easy = 0; Normal = 1; Hard = 2; VeryHard = 3 }[$Difficulty]
if ($ObserveInput -ne 'RIGHT' -and ($Goal -ne 'Observe' -or ($Chapter -lt 2 -and !$GateBoss))) {
    throw 'Non-forward replays need an immediate encounter in Observe'
}
if ($Sustained -and ($Goal -ne 'Observe' -or $GateBoss -or $Chapter -eq 4 -or $ObserveInput -in 'UP','DOWN')) {
    throw 'Sustained needs an Observe soldier encounter and a held direction or neutral'
}
if ($ControlProbe -and ($Goal -ne 'Observe' -or !$Xiaoyu -or $Chapter -notin 0,2 -or
                        $Sustained -or $MoveProbe -or $GateBoss -or $RankPair -or $ObserveInput -ne 'RIGHT')) {
    throw 'ControlProbe needs -Goal Observe -Xiaoyu -Chapter 0 or 2 without other probe or input overrides'
}
if ($MoveProbe -and (!$Sustained -or !$Xiaoyu -or $Chapter -ne 3 -or $RankPair -or $ObserveInput -ne 'NEUTRAL')) {
    throw 'MoveProbe requires a sustained neutral Xiaoyu Fortress opening'
}
if ($GateBoss -and ($Chapter -eq 4 -or $Goal -ne 'Observe')) { throw 'GateBoss needs Observe on 0 to 3' }
if ($RankPair -and ($GateBoss -or !$Xiaoyu -or $Goal -ne 'Observe' -or
                    ($Chapter -ne 3 -and !($Chapter -eq 2 -and $RankPair -eq 3)))) {
    throw 'RankPair needs Observe -Xiaoyu with chapter 2 rank 3 or chapter 3 rank 2 or 3, without GateBoss'
}
if (($Chapter -or $GateBoss) -and (!$Xiaoyu -or $Goal -notin 'Observe','ForwardJab','Jab','Throw')) {
    throw 'Chapter selection is limited to isolated Xiaoyu opening replays'
}
if ($Chapter -eq 4 -and !$WithKeys) { throw 'The Doctor replay needs -WithKeys' }
if (($RetryLimit -or $ResumeFrom) -and $Goal -ne 'Run') { throw 'Profile continuity and retries require Run' }
if ($ResumeFrom) {
    if ($WithKeys) { throw 'Cannot seed keys when continuing an earned profile' }
    $source = Get-Item -LiteralPath $ResumeFrom
    if (!$source.PSIsContainer -or $source.Parent.FullName -ne $PSScriptRoot -or
        $source.Name -notmatch '^\d{8}-\d{6}-CF[0-9a-f]{8}$') { throw 'Expected a private Smoke QA folder' }
    $saved = Join-Path $source.FullName 'tekken-force.ini'
    $keys = @(Select-String -LiteralPath $saved -Pattern '^Progress=([1-3])$')
    if ($keys.Count -ne 1) { throw 'Need one, two or three earned keys' }
    $startKeys = [int]$keys[0].Matches[0].Groups[1].Value
    if (!(Select-String -LiteralPath (Join-Path $source.FullName 'game.log') -SimpleMatch "[classic] progress=$startKeys saved=1" -Quiet)) {
        throw 'Missing live reward in preceding QA run'
    }
    $WithKeys = $startKeys -eq 3
} else {
    $startKeys = if ($WithKeys) { 3 } else { 0 }
}
if ($WithKeys -and $Goal -eq 'Run') { $Stages = 5 }
if (!$WithKeys -and $Stages -eq 5) { throw 'Underground needs -WithKeys in the test profile' }
$play = (Resolve-Path "$PSScriptRoot\..\Play").Path
# Catch a rebuild before replaying an entire chapter sequence. Single
# profile migration tests can opt in. Progression always audits the copies.
if ($ResumeFrom -and !$AllowBuildChange) {
    $priorExe = Join-Path $source.FullName ($source.Name.Substring(16) + '.exe')
    if ((Get-FileHash -LiteralPath $priorExe).Hash -ne (Get-FileHash -LiteralPath "$play\ClassicForce.exe").Hash) {
        throw 'Build changed since ResumeFrom. Start a fresh campaign or use -AllowBuildChange for a migration test.'
    }
}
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
if ($ResumeFrom) {
    Copy-Item -LiteralPath $saved -Destination "$dir\tekken-force.ini" -Force
} else {
    (Get-Content -LiteralPath "$dir\tekken-force.ini" -Raw) -replace '(?m)^Progress=\d+', "Progress=$startKeys" |
        Set-Content -LiteralPath "$dir\tekken-force.ini" -Encoding ascii
}
# Keep the actual entry state for independent continuity checks after the run.
if ($Goal -eq 'Run') {
    Copy-Item -LiteralPath "$dir\tekken-force.ini" -Destination "$dir\entry.ini"
}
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
    TTT2_TF_QA_MOVES = [string][int]$MoveProbe.IsPresent
    TTT2_TF_QA_GATE = [string][int]$GateBoss.IsPresent
    TTT2_TF_QA_RANK_PAIR = [string]$RankPair
    TTT2_TF_DIAG = '1'
    TTT2_TF_GAMEPLAY_TRACE = $trace
    TTT2_INPUT_SCRIPT_ONLY = '1'
    TTT2_INPUT_SCRIPT = '8500:START:120,10500:A:120,12000:A:100,13200:A:100,14400:A:100,15600:A:100,16800:A:100,18000:A:100'
}
# Avoid a delayed A skipping the difficulty picker during scripted menu tests.
if ($menuProbe) { $settings.TTT2_INPUT_SCRIPT = '8500:START:120,10500:A:120' }
if ($Xiaoyu) { $settings.TTT2_TF_QA_XIAOYU = "1" }
if ($CameraTrace) { $settings.TTT2_TF_CAMERA_TRACE = "$dir\camera.jsonl" }
$game = Start-Process -FilePath $exe -WorkingDirectory $dir -Environment $settings -WindowStyle Hidden -PassThru -ArgumentList '--tekken-force',('"{0}"' -f $image) -RedirectStandardError $log -RedirectStandardOutput "$dir\game.out"
$clock = [Diagnostics.Stopwatch]::StartNew()
$reader = $null
$passed = $false
try {
    $selection = 0
    $levelConfirmed = $false
    $levelSent = $false
    $rosterMoved = $false
    $nextMenuPress = 30000
    $lastTick = -1
    $lastState = ''
    $doctorStart = $null
    $firstArena = $null
    $awaitingArena = $null
    $clears = 0
    $retries = 0
    $retryAt = $null
    $attacks = 0
    $timedTick = $null
    $throwStart = $null
    $sawGo = $false
    $observeStart = $null
    $holdQueued = $false
    $gesture = 'approach'
    $nextGesture = 0
    $nextGetUp = 0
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
            if ($Goal -eq 'Throw' -and $line -match '^\[classic-timed\] tick=(\d+) amount=[1-9]\d* points=[1-9]\d*') {
                $timedTick = [long]$Matches[1]
                Write-Output $line
            }
            if ($menuProbe -and $line -match '^\[tf-select\] difficulty=(\d+)') {
                if ([int]$Matches[1] -ne $levelIndex) { throw "Difficulty selection failed for $Difficulty" }
                $levelConfirmed = $true
            }
            if ($line -match '^\[tf-select\] phase (\d+)') {
                $selection = [int]$Matches[1]
                # At low frame rates the difficulty screen can report
                # phase 3 while it is still ignoring direction presses.
                $settle = if ($selection -eq 3 -and $menuProbe) { 1900 } else { 750 }
                $nextMenuPress = $clock.ElapsedMilliseconds + $settle
            }
        }
        if ((Test-Path -LiteralPath $pad) -and $null -eq $observeStart) { continue }
        # Queue the long hold during the stage load. Immediate waves and
        # the Doctor should see the same input on their first tick as Expanded.
        if ($Goal -eq 'Observe' -and !$ControlProbe -and $selection -eq 6 -and !$holdQueued) {
            if ($ObserveInput -in 'LEFT','RIGHT') { Send-GamePad "$ObserveInput $observeHoldMs 0" }
            $holdQueued = $true
        }
        if (!(Test-Path -LiteralPath $trace)) {
            if ($clock.ElapsedMilliseconds -ge $nextMenuPress) {
                if ($menuProbe -and $selection -eq 0) {
                    Send-GamePad @('START 140 900','A 140 400')
                    $nextMenuPress = $clock.ElapsedMilliseconds + 2100
                    continue
                } elseif ($selection -eq 2 -and $RosterStep -and !$rosterMoved) {
                    Send-GamePad @("$RosterStep 115 400",'A 145 200')
                    $rosterMoved = $true
                } elseif ($selection -eq 3 -and !$levelSent -and $levelIndex -ne 1) {
                    $moves = if (!$levelIndex) { 'UP 210 400' } else { @('DOWN 210 400') * ($levelIndex-1) }
                    Send-GamePad (@($moves) + 'A 150 220')
                    $levelSent = $true
                } elseif ($selection -eq 0) { Send-GamePad @('START 150 1200','A 140 900','A 140 600') }
                elseif ($selection -in 2,3) { Send-GamePad 'A 140 150' }
                $nextMenuPress = $clock.ElapsedMilliseconds + 3500
            }
            continue
        }
        $r = Read-LatestTick
        if (!$r -or $lastTick -eq $r.tick) { continue }
        if ($RecordWith -and !$recorder -and $r.chapter -eq $RecordChapter) {
            $recorder = [ForceWindowRecorder]::new($game,$RecordWith,$dir,$RecordSeconds)
            Write-Output "Recording chapter $RecordChapter at tick $($r.tick)"
        }
        $lastTick = $r.tick
        if ($null -eq $firstArena) {
            if ($menuProbe -and !$levelConfirmed) { throw 'Did not confirm requested difficulty' }
            if ($RosterStep -and !$rosterMoved) { throw 'Did not move the roster cursor' }
            $firstArena = $r.arena
        }
        if ($null -ne $awaitingArena) {
            if ($r.arena -eq $awaitingArena) {
                # A previous attack sequence can still own the A button
                # when the tally first becomes ready. Require 180 more
                # actual result ticks before trying a fresh edge. A frozen
                # trace during stage loading never queues another press.
                if ($r.phase -eq 2 -and $r.ready -and $r.tick - $confirmedAt -ge 180) {
                    Write-Output "Confirming the chapter $($r.chapter) tally again at $($r.tick)"
                    Send-GamePad 'A 250 260'
                    $confirmedAt = $r.tick
                }
                continue
            }
            $awaitingArena = $null
            if ($Goal -eq 'Transfer' -and $r.arena -ne $firstArena -and $r.hp -gt 0) { $passed = $true }
        }
        if ($Capture -and $Goal -eq 'Run' -and $r.chapter -eq 4 -and $r.phase -eq 0) {
            if ($null -eq $doctorStart) { $doctorStart = $r.tick }
            if ($r.tick - $doctorStart -ge 115 -and !(Test-Path -LiteralPath (Join-Path $dir 'doctor.png'))) {
                Save-GameFrame 'doctor'
            }
        }
        $state = "$($r.arena)-$($r.wave)-$($r.phase)"
        if ($lastState -ne $state) {
            Write-Output "tick=$($r.tick) arena=$($r.arena) wave=$($r.wave) phase=$($r.phase) hp=$($r.hp) score=$($r.score) scroll=$($r.scroll) clock=$($r.frames)"
            $lastState = $state
            Start-Sleep -Milliseconds 100
            Save-GameFrame "tick-$lastTick-$state"
        }
        if ($ControlProbe) {
            if ($r.chapter -ne $Chapter -or $r.phase -notin 0,1 -or $r.hp -le 0) {
                throw "Control probe left the opening encounter at $lastTick"
            }
            if ($null -eq $observeStart) { $observeStart = $lastTick }
            if ($lastTick - $observeStart -gt 400) { throw "Control probe stalled in $gesture. See $trace" }
            if ($lastTick - $observeStart -lt 15 -or $clock.ElapsedMilliseconds -lt $nextGesture -or
                (Test-Path -LiteralPath $pad)) { continue }
            if ($gesture -eq 'approach') {
                # Repeat short bursts only in GO. The number of guest ticks
                # per pad pulse varies with shader compilation and capture.
                if ($r.phase -eq 1) {
                    Send-GamePad 'RB+RIGHT 410 0'
                    $nextGesture = $clock.ElapsedMilliseconds + 505
                    continue
                }
                if ($r.axes[0] -or $r.run -or !$r.canWalk -or $r.target -lt 0) { continue }
                Write-Output "Control probe up at tick $lastTick"
                Send-GamePad 'UP 115 0'
                $stepTick = $lastTick
                $gesture = 'step'
            } elseif ($gesture -eq 'step') {
                # Leave the full nine-tick sidestep clear of other commands.
                if ($lastTick - $stepTick -lt 19 -or !$r.canWalk -or $r.target -lt 0) { continue }
                $back = if ($r.enemies[$r.target].along -lt 0) { 'RIGHT' } else { 'LEFT' }
                Write-Output "Control probe $back, release lock, relock and jab at tick $lastTick"
                Send-GamePad @("$back 240 145",'RB 510 180','RB 115 215','X 130 0')
                $nextGesture = $clock.ElapsedMilliseconds + 1950
                $sequenceTick = $lastTick
                $gesture = 'finish'
            } elseif ($lastTick - $sequenceTick -ge 45) {
                # Verify every tick in the saved trace after closing it.
                $passed = $true
                break
            }
            continue
        }
        if ($Goal -eq 'Throw') {
            if ($r.chapter -ne $Chapter -or $r.phase -eq 3) { throw 'Throw replay left the selected fight' }
            if ($null -ne $timedTick) {
                # Preserve the tail of a multi-part throw and check the
                # award independently with VerifyThrow.py after shutdown.
                if ($r.tick -ge $timedTick + 90 -and $attacks -gt 0) { $passed = $true; break }
                continue
            }
            if ($null -eq $throwStart) { $throwStart = $r.tick }
            if ($r.tick -gt $throwStart + 1600 -or $r.phase -eq 2) {
                throw "No positive timed damage after $attacks throw attempts. See $log"
            }
            if ($r.down) {
                # Both actors can have posture 12 during a grapple.
                if ($r.posture -eq 13) { Send-GamePad 'RIGHT 160 120'; Start-Sleep -Milliseconds 250 }
                continue
            }
            if ($r.phase -eq 1 -or $r.target -lt 0) {
                Send-GamePad 'RIGHT 180 10'
                Start-Sleep -Milliseconds 160
                continue
            }
            $victim = $r.enemies[$r.target]
            if (!$victim.live -or !$victim.hp -or $victim.posture -ge 12 -or !$r.canWalk) { continue }
            if ($victim.range -gt 1360) {
                $toward = if ($victim.along -lt 0) { 'LEFT' } else { 'RIGHT' }
                Send-GamePad "$toward 140 30"
                Start-Sleep -Milliseconds 155
            } else {
                $buttons = if ($attacks % 2) { 'Y+B' } else { 'X+A' }
                ++$attacks
                Write-Output "Throw $buttons tick=$($r.tick) slot=$($r.target) range=$($victim.range)"
                Send-GamePad "$buttons 105 180"
                Start-Sleep -Milliseconds 265
            }
            continue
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
            if ($Capture -and $r.phase -eq 0 -and $r.tick - $observeStart -ge 115 -and
                !(Test-Path -LiteralPath "$dir\fight.png")) {
                Save-GameFrame 'fight'
            }
            # The move fixture includes a knockdown. Without a direction
            # the neutral defender may stay down for the rest of the test.
            # Tap forward only on the floor. Leave wake protection intact.
            if ($MoveProbe -and $r.down -and $r.posture -eq 13 -and $r.hp -gt 0 -and
                $clock.ElapsedMilliseconds -ge $nextGetUp -and !(Test-Path -LiteralPath $pad)) {
                Send-GamePad 'RIGHT 190 0'
                $nextGetUp = $clock.ElapsedMilliseconds + 400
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
        if ($r.phase -eq 3) {
            if ($null -eq $retryAt) {
                if ($retries -ge $RetryLimit) { throw "Defeat on arena $($r.arena), wave $($r.wave). See $log" }
                ++$retries
                $retryAt = $clock.ElapsedMilliseconds + 2300
                Write-Output "Retry $retries of $RetryLimit on chapter $($r.chapter) after defeat at $($r.tick)"
            } elseif ($clock.ElapsedMilliseconds -ge $retryAt) {
                # Use Practice's normal reset buttons. The run restores its
                # own stage-entry clock and score and awards keys on clear.
                Send-GamePad 'BACK+A 170 400'
                $retryAt = $clock.ElapsedMilliseconds + 5500
            }
            continue
        }
        if ($null -ne $retryAt) {
            if ($r.chapter -ne $clears) { throw 'Retry changed chapter' }
            $retryAt = $null
            $attacks = 0
        }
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
            $confirmedAt = $r.tick
            Start-Sleep -Milliseconds 200
            Send-GamePad 'A 250 260'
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
        # Jun's 3+4 publishes airborne postures 25/26 with attack
        # shapes. A get-up kick here would replace her next attack.
        $junRun = $Goal -eq 'Run' -and !$Xiaoyu
        $jumpAttack = $junRun -and !$r.wakeProtected -and $r.shapes -and $r.posture -in 25,26
        if ($r.down -and !$jumpAttack) {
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
        } elseif ($junRun -and !$r.boss -and
                  ($enemy.range -le 1770 -or
                   ($enemy.range -le 2480 -and $enemy.role -in 'entry','approach','windup'))) {
            # Intercept the rush before the next pad sample. Holding
            # forward across a running kick leaves Jun open on entry.
            $attacks++
            if ($attacks -eq 1) { Save-GameFrame 'contact' }
            Send-GamePad @('A+B 75 55','A+B 75 55')
            Start-Sleep -Milliseconds 230
        } elseif ($enemy.range -gt 1950) {
            Send-GamePad "$toward 270 10"
            Start-Sleep -Milliseconds 245
        } else {
            $attacks++
            if ($attacks -eq 1) { Save-GameFrame 'contact' }
            # Jun's neutral 3+4 covers two close opponents. Avoid feeding
            # a forward transition into it during an incoming string.
            if ($junRun -and $enemy.range -lt 1620 -and $attacks % 5) {
                # Pulse through the end of recovery. A long button hold
                # can miss neutral when the two opponents alternate.
                Send-GamePad @('A+B 78 80','A+B 78 80')
                Start-Sleep -Milliseconds 285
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
        $progress = $startKeys + 1
        if (!(Select-String -Path "$dir\tekken-force.ini" -Pattern "^Progress=$progress$" -Quiet)) {
            throw "Expected saved Progress=$progress"
        }
    }
    if ($RecordWith -and !$recorder) { throw "Never reached recording chapter $RecordChapter" }
} finally {
    try {
        try {
            if ($recorder) { $recorder.StopCapture() }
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
    } finally {
        if ($recorder) {
            try { $recorder.Dispose() }
            catch {
                if ($passed) { throw }
                Write-Warning $_
            }
        }
    }
}
if ($recorder) { Write-Output "Recorded $($recorder.Frames) frames in replay.mp4" }
if ($ControlProbe) { & "$PSScriptRoot\VerifyControls.ps1" -Trace $trace -Chapter $Chapter }
Write-Output "PASS $Goal after $([int]$clock.Elapsed.TotalSeconds)s"
