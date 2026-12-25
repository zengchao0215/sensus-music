@echo off
setlocal
if not defined MUSIC_PREVIEW_PYTHON set "MUSIC_PREVIEW_PYTHON=D:\Volvo-Qt511\qml-host-test\runtime\python.exe"
"%MUSIC_PREVIEW_PYTHON%" "%~dp0preview.py" %*
exit /b %errorlevel%
