#requires -Version 7.4
# Four offline runs. Each new profile must inherit the preceding earned
# settings byte for byte. Never write to the Play profile or seed a key.
param(
    [string]$Python = 'python',
    [string]$GameDir = 'C:\Codex\M12-New-PC\Game',
    [ValidateRange(30,3600)] [int]$TimeoutSec = 1800,
    [ValidateSet('Easy','Normal','Hard','VeryHard')] [string]$Difficulty = 'Normal',
    [ValidateRange(0,20)] [int]$RetryLimit = 6,
    [ValidateCount(0,4)] [string[]]$Completed = @(),
    [switch]$CaptureFinal,
    [string]$RecordFinalWith,
    [switch]$AllowMixedBuilds
)
$ErrorActionPreference = 'Stop'
$null = Get-Command $Python -CommandType Application
if ($RecordFinalWith -and $Completed.Count -lt 4) {
    $RecordFinalWith = (Get-Command $RecordFinalWith -CommandType Application -ErrorAction Stop).Source
}
if ($AllowMixedBuilds -and $Completed.Count -ne 4) {
    throw 'Mixed builds are allowed only when auditing four completed runs'
}
$builds = @()
$previous = $null
for ($key = 0; $key -lt 4; ++$key) {
    $stages = if ($key -eq 3) { 5 } else { 4 }
    if ($key -lt $Completed.Count) {
        $folder = (Resolve-Path -LiteralPath $Completed[$key]).Path
    } else {
        $options = @{
            Goal = 'Run'
            Difficulty = $Difficulty
            TimeoutSec = $TimeoutSec
            GameDir = $GameDir
            RetryLimit = $RetryLimit
        }
        if ($previous) { $options.ResumeFrom = $previous }
        if ($CaptureFinal -and $key -eq 3) { $options.Capture = $true }
        if ($RecordFinalWith -and $key -eq 3) {
            $options.RecordWith = $RecordFinalWith
            $options.RecordChapter = 4
            $options.RecordSeconds = 120
        }
        & "$PSScriptRoot\Smoke.ps1" @options | Tee-Object -Variable runLog
        $started = @($runLog -match '^QA folder ')
        if ($started.Count -ne 1) { throw 'Could not identify the completed QA run' }
        $folder = $started[0].Substring(10)
    }
    # Hash the executable actually copied into each QA profile. The
    # current Play executable can change between launches or after a run.
    $copies = @(Get-ChildItem -LiteralPath $folder -File -Filter 'CF*.exe' |
        Where-Object Name -Match '^CF[0-9a-f]{8}\.exe$')
    if ($copies.Count -ne 1) { throw "Expected one Smoke executable in $folder" }
    $sha = (Get-FileHash -Algorithm SHA256 -LiteralPath $copies[0].FullName).Hash
    Write-Output "Run $($key+1) executable SHA-256 $sha"
    if ($key -and $sha -ne $builds[0] -and !$AllowMixedBuilds) {
        throw "Build changed before run $($key+1). Expected $($builds[0]), found $sha"
    }
    $builds += $sha
    if ($previous) {
        $before = (Get-FileHash -LiteralPath "$previous\tekken-force.ini").Hash
        $after = (Get-FileHash -LiteralPath "$folder\entry.ini").Hash
        if ($before -ne $after) { throw "Profile discontinuity before run $($key+1)" }
    }
    Write-Output "Verifying $folder from progress $key"
    $archiveArgs = @()
    if ($AllowMixedBuilds) { $archiveArgs += '--legacy-underground' }
    & $Python -B "$PSScriptRoot\Verify.py" $folder --clears $stages --strict --soldiers --initial-progress $key --allow-retries @archiveArgs
    if ($LASTEXITCODE) { throw "Failed campaign verification for $folder" }
    $previous = $folder
}
$distinct = @($builds | Sort-Object -Unique)
if ($distinct.Count -eq 1) {
    Write-Output "PASS all four QA executables share SHA-256 $($builds[0])"
} else {
    Write-Warning "Archived campaign used $($distinct.Count) different executable builds"
}
Write-Output 'PASS earned three keys and cleared Underground in four linked runs'
