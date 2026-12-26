@echo off
setlocal
pushd "%~dp0Play" || exit /b 1
set "TTT2_VFS_ROOT=C:\Codex\M12-New-PC\Game"
if defined TTT2_GAME_DIR set "TTT2_VFS_ROOT=%TTT2_GAME_DIR%"
if not exist "%TTT2_VFS_ROOT%\tekken.img" (
  echo Missing TTT2 game in "%TTT2_VFS_ROOT%". Set TTT2_GAME_DIR to your Game folder.
  pause
  popd
  exit /b 1
)
if not exist ClassicForce.exe (
  echo Missing ClassicForce.exe. Run Build.ps1 in the ClassicForce folder.
  pause
  popd
  exit /b 1
)
set "LOCALAPPDATA=%CD%\profile"
set "TTT2_SAVE_ROOT=%LOCALAPPDATA%\TTT2Recomp\saves"
set "TTT2_SETTINGS_INI=%CD%\settings.ini"
set "TTT2_TF_CONFIG=%CD%\tekken-force.ini"
set "TTT2_GPU_HW=1"
set "TTT2_FBDUMP=0"
set "TTT2_INSTANCE=ClassicForce"
set "TTT2_INPUT_SCRIPT="
set "TTT2_INPUT_SCRIPT_ONLY="
set "TTT2_TF_AUTOUSER="
set "TTT2_TF_CAMERA="
set "TTT2_TF_REACH_FRAMES="
set "TTT2_TF_DIAG="
set "TTT2_TF_GAMEPLAY_TRACE="
set "TTT2_TF_SELDIAG="
set "TTT2_TF_LOOK_TRACE="
set "TTT2_TF_CAMERA_TRACE="
if not exist "%LOCALAPPDATA%" mkdir "%LOCALAPPDATA%"
echo Choose TEKKEN FORCE at the top of the main menu.
"%CD%\ClassicForce.exe" --tekken-force "%TTT2_VFS_ROOT%\tekken.img" > "classic.log" 2>&1
set "result=%errorlevel%"
if not "%result%"=="0" (
  echo Game exited with code %result%. See Play\classic.log.
  pause
)
popd
exit /b %result%
