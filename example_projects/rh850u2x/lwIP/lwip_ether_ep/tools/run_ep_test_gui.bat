@echo off
rem ---------------------------------------------------------------------------
rem Runs ep_test_gui.py (GUI to test the Ethernet example projects from the PC).
rem ---------------------------------------------------------------------------
setlocal
title ep_test_gui

rem Work in the folder of this file, so that the tool can be started from anywhere.
cd /d "%~dp0"

if not exist "ep_test_gui.py" (
    echo [ERROR] ep_test_gui.py was not found in "%CD%".
    goto :end
)

rem Use the first Python that has the module scapy: "python", then the "py -3" launcher.
set "PYTHON="
for %%C in ("python" "py -3") do (
    if not defined PYTHON (
        %%~C -c "import scapy, tkinter" >nul 2>nul
        if not errorlevel 1 set "PYTHON=%%~C"
    )
)
if not defined PYTHON (
    echo [ERROR] No Python 3 with the modules scapy and tkinter was found.
    echo         Install Python 3, then run: python -m pip install scapy
    goto :end
)

rem Sending raw frames may need the rights of an administrator and Npcap.
"%SystemRoot%\System32\net.exe" session >nul 2>nul
if errorlevel 1 (
    echo [WARNING] This window is not an administrator. If ARP, ICMP, IGMP or UDP get no answer,
    echo           close it and run this file with "Run as administrator".
    echo.
)

echo Starting ep_test_gui.py with: %PYTHON%
%PYTHON% ep_test_gui.py
if errorlevel 1 (
    echo.
    echo ep_test_gui.py finished with exit code %errorlevel%.
    goto :end
)
endlocal
exit /b 0

:end
echo.
pause
endlocal
