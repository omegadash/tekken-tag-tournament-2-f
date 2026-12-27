#requires -Version 7.4
# Smoke.ps1 -Goal Observe -Xiaoyu -WithKeys -Chapter 0 -ControlProbe
# VerifyControls.ps1 -Chapter 0 -Trace .\QA\<folder>\gameplay.jsonl
# Chapter 2 starts locked and skips the GO sprint. Guard is a held
# direction away from a live target. A CPU hit or block isn't required.
param(
    [Parameter(Mandatory)] [string]$Trace,
    [ValidateSet(0,2)] [int]$Chapter = 0
)
$ErrorActionPreference = 'Stop'
$stage = if ($Chapter -eq 0) { 'sprint' } else { 'neutral' }
$travel = $step = $back = 0
$last = $null
foreach ($line in [IO.File]::ReadLines((Resolve-Path -LiteralPath $Trace).Path)) {
    $r = ConvertFrom-Json -InputObject $line
    if ($r.chapter -ne $Chapter -or $r.phase -notin 0,1 -or $r.hp -le 0 -or
        ($null -ne $last -and $r.tick -ne $last.tick + 1)) {
        throw "Unexpected chapter, phase, KO or discontinuous trace at tick $($r.tick)"
    }
    $x, $z = $r.axes
    $locked = !$r.free -and $r.target -ge 0 -and $r.generation -gt 0 -and
              $r.enemies[$r.target].live -and $r.enemies[$r.target].gen -eq $r.generation
    if ($stage -eq 'sprint') {
        if ($r.rb) { throw "Sprint issued a target action at tick $($r.tick)" }
        if ($r.phase -eq 1 -and $x -gt 0 -and $r.run -and $r.free -and $last) {
            $travel += $r.along - $last.along
        }
        if ($r.phase -eq 0) {
            if ($travel -lt 800) { throw "Insufficient sprint travel $travel" }
            $stage = 'neutral'
        }
    }
    if ($stage -ne 'sprint' -and ($r.phase -ne 0 -or $r.wave -ne 2)) {
        throw "Left first fight at tick $($r.tick)"
    }
    switch ($stage) {
        neutral {
            if ($locked -and !$x -and !$z -and !$r.run -and $r.canWalk) { $stage = 'up' }
        }
        up {
            if ($locked -and !$x -and $z -lt 0) { $startDepth = $r.depth; $stage = 'step' }
        }
        step {
            if ($locked -and !$z -and !$x -and $r.motion -eq 'step') {
                if (++$step -eq 9) {
                    $distance = [math]::Round($r.depth - $startDepth)
                    if ($distance -lt 500 -or $distance -gt 950) { throw "Unexpected Up travel $distance" }
                    $stage = 'back'
                }
            } elseif ($step) { throw "Interrupted sidestep after $step ticks" }
        }
        back {
            if ($locked -and !$z -and $x * $r.enemies[$r.target].along -lt 0) {
                if (++$back -ge 2) { $stage = 'release' }
            } else { $back = 0 }
        }
        release {
            if ($r.rb -eq 3 -and $r.free -and !$r.pin -and $r.target -eq -1) { $stage = 'nearest' }
        }
        nearest {
            if ($r.rb -eq 2 -and !$r.free) { $stage = 'pin' }
        }
        pin {
            if ($locked -and $r.pin -and !$r.committed) { $victim = $r.generation; $stage = 'attack' }
        }
        attack {
            if ($locked -and $r.pin -and $r.committed -and $r.single -and $r.commitGen -eq $victim -and
                $r.generation -eq $victim -and $r.motion -eq 'native') {
                Write-Output "PASS controls chapter=$Chapter sprint=$([math]::Round($travel)) up=$distance stepTicks=$step back=held release=1 pin=$victim attackTick=$($r.tick)"
                return
            }
        }
    }
    $last = $r
}
throw "Incomplete control probe at $stage, last tick $($last.tick). See $Trace"
