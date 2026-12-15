@echo off
setlocal
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0check_test_env.ps1" %*
exit /b %ERRORLEVEL%
