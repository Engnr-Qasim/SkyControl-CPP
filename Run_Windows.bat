@echo off
cd /d "%~dp0"
where g++ >nul 2>&1
if errorlevel 1 (
 echo g++ was not found on PATH. See START_HERE.txt for the Code::Blocks method.
 pause
 exit /b 1
)
g++ -std=c++17 -Wall -Wextra main.cpp Flight.cpp Arrival.cpp Departure.cpp Runway.cpp Tower.cpp -o SkyControl.exe
if errorlevel 1 (
 echo Build failed. Read the compiler messages above.
 pause
 exit /b 1
)
SkyControl.exe
pause
