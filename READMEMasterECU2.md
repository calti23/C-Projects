# Master ECU 2

This C program demonstrates a unified master controller that simulates six different electronic control unit (ECU) profiles. Each profile is implemented as a finite state machine (FSM), with its own state handlers and simulated input signals.

## ECU profiles

- **Autonomous car** — startup checks, navigation, obstacle avoidance, reversing, emergency handling, and charging
- **Autonomous train** — depot and door control, acceleration, cruising, station approach, track switching, braking, signal stops, and evacuation
- **Formula racing car** — race preparation, racing, ERS/DRS, pit stops, safety-car response, tire and brake protection, and fault handling
- **Vessel (USV)** — pre-sail checks, transit, dynamic positioning, obstacle maneuvers, docking, and emergency responses
- **Spacecraft** — attitude control, solar pointing, orbital maneuvers, payload imaging, and safe mode
- **Aircraft (UAV)** — pre-flight checks, takeoff, waypoint cruising, gust response, return-to-home, and emergency landing

## How the simulation works

The controller runs for 120 steps. It switches to the next ECU profile every 20 steps and generates randomized signals for the active profile at each step. Each ECU retains its own current state while inactive. The program prints state-handler messages and each step's state transition to the terminal.

Because its inputs are randomized and its handlers are simplified, this is an educational state-machine simulation only. It is not suitable for controlling real vehicles, aircraft, vessels, spacecraft, or other safety-critical systems.

## Requirements

- GCC or another C compiler
- A command-line terminal

## Build and run

From the repository root, compile and run the program with GCC:

```bash
gcc "Master ECU2.c" -o master_ecu2
./master_ecu2
```

The source includes a Windows console-color command (`COLOR D`). On non-Windows systems that command may report an error; it does not affect the simulation.
