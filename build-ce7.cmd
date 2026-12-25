@echo off
setlocal EnableExtensions
if not defined SENSUS_SDK set "SENSUS_SDK=%~dp0..\sensus-sdk-source\sensus-sdk-master\sdk"
if not defined QMAKE_CE set "QMAKE_CE=D:\Volvo-Qt511\qt-toradex-ce7-arm-5.1.1\bin\qmake.exe"
if not defined VS2008_VARS set "VS2008_VARS=D:\Program Files (x86)\Microsoft Visual Studio 9.0\Common7\Tools\vsvars32.bat"
if not exist "%SENSUS_SDK%\spa\sensus_spa.pri" (
  echo ERROR: SENSUS_SDK must point to the SDK folder that contains spa\sensus_spa.pri.
  exit /b 1
)
if not exist "%QMAKE_CE%" (
  echo ERROR: Cannot find the Qt CE qmake.exe.
  exit /b 1
)
where nmake >nul 2>nul
if errorlevel 1 (
  call "%VS2008_VARS%"
  if errorlevel 1 exit /b 1
)
if not exist "%~dp0app" mkdir "%~dp0app"
pushd "%~dp0project"
if errorlevel 1 exit /b 1
"%QMAKE_CE%" -spec wince70-toradex-armv4i-msvc2008 SensusMusic.pro CONFIG+=release
if errorlevel 1 goto failed
nmake
if errorlevel 1 goto failed
if not exist "..\app\SensusMusic.exe" goto failed
popd
echo Built app\SensusMusic.exe
exit /b 0
:failed
popd
exit /b 1
