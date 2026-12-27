#requires -Version 7.4
# Reuse the private profile, trace and process lifetime from Smoke.ps1.
param(
    [string]$RecordWith,
    [string]$Python = 'python',
    [ValidateRange(30,3600)] [int]$TimeoutSec = 240,
    [string]$GameDir = 'C:\Codex\M12-New-PC\Game'
)
$ErrorActionPreference = 'Stop'
$null = Get-Command $Python -CommandType Application
& "$PSScriptRoot\Smoke.ps1" -Goal Observe -RecordWith $RecordWith -MoveProbe -Sustained -Xiaoyu -WithKeys -Chapter 3 -ObserveInput NEUTRAL -GameDir $GameDir -TimeoutSec $TimeoutSec |
    Tee-Object -Variable capture
$folder = @($capture -match '^QA folder ')
if ($folder.Count -ne 1) { throw 'Expected an isolated observation folder' }
& $Python -B "$PSScriptRoot\VerifyMoves.py" $folder[0].Substring(10)
if ($LASTEXITCODE) { throw "Soldier clip verification failed ($LASTEXITCODE)" }
