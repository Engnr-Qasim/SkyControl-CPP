# SkyControl

A C++17 console simulator for **four active aircraft and two runways**. What happens to a waiting flight when another aircraft declares an emergency or a runway closes? Advance one turn at a time to see the queue change.

CSE-208L · Object-Oriented Programming Lab · UET Peshawar

## Run the program

**Code::Blocks** — Open `SkyControl.cbp` and press **F9**. Use a GNU compiler with C++17 support. The project builds all six source files together.

**Windows** — With g++ on PATH, double-click `Run_Windows.bat`.

**Terminal** — From the repository root, compile with

```sh
g++ -std=c++17 -Wall -Wextra main.cpp Flight.cpp Arrival.cpp Departure.cpp Runway.cpp Tower.cpp -o SkyControl
```

Run `./SkyControl` on Linux or macOS, or `.\SkyControl.exe` in Windows PowerShell.

## Try the emergency scenario

Enter each value on its own line.

| Input | What to watch |
|---|---|
| `1` | Four flights join the queue. QR402 leads with 15% fuel. |
| `4` then `PA105` | PA105 moves from last place to first. |
| `5` | PA105 and QR402 occupy the two runways. |
| `5` | PA105 departs and PK301 starts landing. |
| `5` | QR402 lands and EK205 starts takeoff. |
| `5` | Both runways become available. |
| `0` | Save both reports and exit. |

The completed flights waited 0, 0, 1 and 2 turns. Their mean waiting time is **0.75 turns**. Runway service time is excluded.

[Demo input](Example/DemoInput.txt) · [Expected flight log](Example/FlightLog.txt) · [Expected report](Example/SkyReport.txt)

## Test a closure

Start an empty session. Enter `6`, `1`, `6`, `2` to close both runways. Enter `2`, `PK786`, `10` to add an arrival with 10% fuel. Press `5` twice. The first turn reduces the fuel to 5%. The second diverts the flight. Repeat the runway commands to reopen both runways.

Use `3` to add a departure. Option `7` overwrites SkyReport.txt and FlightLog.txt in the working directory without ending the simulation. The files under Example are separate reference outputs.

## Design

| Class | Responsibility |
|---|---|
| [Flight](Flight.h) | Abstract interface and shared state. The comparison operator orders waiting aircraft. |
| [Arrival](Arrival.cpp) | Models fuel consumption, diversion and two-turn landings. |
| [Departure](Departure.cpp) | Models one-turn takeoffs and raises priority after three waiting turns. |
| [Runway](Runway.cpp) | Owns at most one flight and tracks remaining service time. |
| [Tower](Tower.cpp) | Manages the queue, runway assignments, event log and statistics. |

The tower transfers ownership of a flight to a runway using `std::unique_ptr`. Virtual functions select the appropriate behavior for arrivals and departures. An emergency reorders waiting requests without interrupting an occupied runway.

![SkyControl class diagram](SkyControl_UML.png)

The scheduling rules and fuel model are fictional classroom assumptions. This program is unsuitable for real aviation operations.
