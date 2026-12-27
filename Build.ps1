param([int]$Jobs=5,[switch]$TestsOnly,[switch]$RecompilePpc,[string]$Base="C:\Codex\M12-New-PC")
$ErrorActionPreference="Stop"
Set-Location $PSScriptRoot
$tools="$Base\BuildTools"
$vc="$tools\local\VC\Tools\MSVC\14.44.35207"
$sdk="$tools\local\c"
$inc="$sdk\Include\10.0.26100.0"
$cmake="$tools\local\Common7\IDE\CommonExtensions\Microsoft\CMake"
$env:PATH="$tools\LLVM\bin;$cmake\CMake\bin;$cmake\Ninja;$vc\bin\Hostx64\x64;$sdk\bin\10.0.26100.0\x64;$env:PATH"
$env:INCLUDE="$vc\include;$inc\ucrt;$inc\um;$inc\shared;$inc\winrt;$inc\cppwinrt"
$env:LIB="$vc\lib\x64;$sdk\um\x64;$sdk\ucrt\x64"
$env:VCToolsInstallDir="$vc\"
$deps="$Base/Dependencies".Replace('\','/')
$port="$PWD\port"
foreach ($header in 'classic_scripts.h','classic_cues.h','classic_ai_data.h') {
    if (!(Test-Path -LiteralPath "$port\src\runtime\kernel\$header")) {
        throw "Run python Import-Force.py with your Tekken 3 Expanded installation before building."
    }
}
if (!(Select-String -LiteralPath "$port\src\runtime\kernel\classic_scripts.h" -SimpleMatch "soldierNames[]" -Quiet)) {
    throw "Classic Force needs updated local tables. Run python Import-Force.py with your Expanded installation."
}
if(!(Test-Path "$port\src\runtime\kernel_stubs.gen.cpp")){ Copy-Item "$deps/kernel_stubs.gen.cpp" "$port\src\runtime\" }
$lib = if (!$RecompilePpc -and (Test-Path "$Base\M1417-Build\tekken_ppc.lib")) { "$Base\M1417-Build\tekken_ppc.lib" } else { "" }
cmake -S $port -B Build -G Ninja "-DTTT2_EXISTING_PPC:FILEPATH=$lib" -DCMAKE_C_COMPILER=clang-cl -DCMAKE_CXX_COMPILER=clang-cl -DCMAKE_BUILD_TYPE= -DTTT2_PPC_OPT_LEVEL=1 -DTTT2_LOCAL_SAVES=ON "-DPPC_DIR=$deps/ppc" "-DXENON_UTILS=$deps/XenonUtils" "-DSIMDE_DIR=$deps/simde" "-DFFMPEG_SRC=$deps/FFmpeg-n7.1" "-DFFMPEG_BUILD=$deps/FFmpeg-config"
if($LASTEXITCODE){exit $LASTEXITCODE}
cmake --build Build --target tekken_force_controls_test tekken_force_camera_test tekken_force_classic_test tekken_force_sound_test tekken_force_ai_test tekken_force_damage_test tekken_force_reaction_test tekken_force_soldier_test tekken_force_pressure_test --parallel $Jobs
if($LASTEXITCODE){exit $LASTEXITCODE}
ctest --test-dir Build -R '^tekken_force_(controls|camera|classic|sound|ai|damage|reaction|soldier|pressure)$' --output-on-failure
if($LASTEXITCODE -or $TestsOnly){exit $LASTEXITCODE}
cmake --build Build --target tekken_recomp --parallel $Jobs
if($LASTEXITCODE){exit $LASTEXITCODE}
New-Item -ItemType Directory -Force -Path Play | Out-Null
# Never reset an existing player's settings or keys when updating the binary.
foreach ($name in 'settings.ini','tekken-force.ini') {
    if (!(Test-Path -LiteralPath "Play\$name")) {
        Copy-Item -LiteralPath "port\tools\classic-default-$name" -Destination "Play\$name"
    }
}
foreach ($dll in 'msvcp140.dll','msvcp140_atomic_wait.dll','vcruntime140.dll','vcruntime140_1.dll') {
    if (!(Test-Path -LiteralPath "Play\$dll")) {
        Copy-Item -LiteralPath "$vc\bin\Hostx64\x64\$dll" -Destination "Play\$dll"
    }
}
Copy-Item Build\tekken_recomp.exe Play\ClassicForce.exe
