@echo off
setlocal EnableDelayedExpansion
REM ==========================================
REM CONFIGURARE
REM ==========================================
set "SOURCE_ROOT1=C:\Users\internship\Desktop\1"
set "SOURCE_ROOT2=C:\Users\internship\Desktop\2"
set "SERVER_ROOT=C:\Users\internship\Desktop\TestBackup"

set "LOGDIR=%~dp0Logs"
if not exist "%LOGDIR%" mkdir "%LOGDIR%"
set "LOGFILE=%LOGDIR%\CopyLog.txt"

echo.>>"%LOGFILE%"
echo =========================================>>"%LOGFILE%"
echo %DATE% %TIME%>>"%LOGFILE%"
echo Calculator: %COMPUTERNAME%>>"%LOGFILE%"
echo =========================================>>"%LOGFILE%"

REM ==========================================
REM PROCESARE PRIMA SURSA -> TestBackup\COMPUTERNAME\
REM ==========================================
set "SOURCE_ROOT=%SOURCE_ROOT1%"
set "DEST_ROOT=%SERVER_ROOT%\%COMPUTERNAME%"
for /f "usebackq delims=" %%E in ("%~dp0Extensions.lst") do (
    call :XCopyExt "%%E"
)

REM ==========================================
REM PROCESARE A DOUA SURSA -> TestBackup\COMPUTERNAME\daten\
REM ==========================================
set "SOURCE_ROOT=%SOURCE_ROOT2%"
set "DEST_ROOT=%SERVER_ROOT%\%COMPUTERNAME%\daten"
for /f "usebackq delims=" %%E in ("%~dp0Extensions.lst") do (
    call :XCopyExt "%%E"
)

echo Finalizat.>>"%LOGFILE%"
goto :EOF

REM ==========================================
REM COPIERE INCREMENTALA - doar fisiere noi/modificate
REM /D  -> copiaza doar daca sursa e mai noua decat destinatia
REM        (sau daca destinatia nu exista deloc)
REM /S  -> include subfolderele
REM /I  -> trateaza destinatia ca folder (evita promptul)
REM /Y  -> suprascrie fara confirmare
REM /C  -> continua chiar daca apare o eroare la un fisier
REM ==========================================
:XCopyExt
set "MASK=%~1"
if not exist "%DEST_ROOT%" mkdir "%DEST_ROOT%"

xcopy "%SOURCE_ROOT%\%MASK%" "%DEST_ROOT%\" /S /E /I /D /Y /C >> "%LOGFILE%" 2>&1

goto :EOF