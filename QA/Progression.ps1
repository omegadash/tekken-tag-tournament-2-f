#requires -Version 7.4
# Four offline runs. Each new profile must inherit the preceding earned
# settings byte for byte. Never write to the Play profile or seed a key.
param(
    [string]$Python = 'python',
    [string]$GameDir = 'C:\Codex\M12-New-PC\Game',
    [ValidateRange(30,3600)] [int]$TimeoutSec = 1800,
    [ValidateSet('Easy','Normal','Hard','VeryHard')] [string]$Difficulty = 'Normal',
    [ValidateRange(0,20)] [int]$RetryLimit = 6,
    [ValidateCount(0,4)] [string[]]$Completed = @()
)
$ErrorActionPreference = 'Stop'
$null = Get-Command $Python -CommandType Application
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
        & "$PSScriptRoot\Smoke.ps1" @options | Tee-Object -Variable runLog
        $started = @($runLog -match '^QA folder ')
        if ($started.Count -ne 1) { throw 'Could not identify the completed QA run' }
        $folder = $started[0].Substring(10)
    }
    if ($previous) {
        $before = (Get-FileHash -LiteralPath "$previous\tekken-force.ini").Hash
        $after = (Get-FileHash -LiteralPath "$folder\entry.ini").Hash
        if ($before -ne $after) { throw "Profile discontinuity before run $($key+1)" }
    }
    Write-Output "Verifying $folder from progress $key"
    & $Python -B "$PSScriptRoot\Verify.py" $folder --clears $stages --strict --soldiers --initial-progress $key --allow-retries
    if ($LASTEXITCODE) { throw "Failed campaign verification for $folder" }
    $previous = $folder
}
Write-Output 'PASS earned three keys and cleared Underground in four linked runs'
