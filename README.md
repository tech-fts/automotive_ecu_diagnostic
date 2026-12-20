# Automotive ECU Diagnostic & Fault Management System

A C11-based automotive ECU diagnostic simulation that monitors vehicle parameters, detects abnormal conditions, manages Diagnostic Trouble Codes (DTCs), and maintains fault history.

## Project Overview

The Automotive ECU Diagnostic & Fault Management System is an educational software project designed to simulate the fundamental behaviour of an Electronic Control Unit (ECU).

The system will simulate vehicle sensor readings, monitor operating conditions, identify potential faults, generate diagnostic trouble codes, and store fault records for future analysis.

This project runs entirely on a computer without requiring a physical vehicle, microcontroller, or external hardware.

## Development Status

The project is in its initial development stage. The architecture, features, file structure, and roadmap below describe the planned implementation. The application and build instructions will be added as the modules are developed.

## Project Objectives

- Simulate an automotive Electronic Control Unit.
- Generate simulated vehicle sensor readings.
- Monitor engine temperature, battery voltage, engine RPM, and vehicle speed.
- Detect abnormal vehicle operating conditions.
- Generate and manage Diagnostic Trouble Codes (DTCs).
- Store fault history in CSV files.
- Search and clear stored diagnostic fault codes.
- Display ECU operational and diagnostic status.
- Generate diagnostic reports.

## System Architecture

The project follows a modular C architecture, separating ECU management, sensor simulation, diagnostics, fault management, memory handling, and file operations.

```text
Application
    |
    v
  main.c
    |
    v
  ecu.c
    |
    +------ sensor.c
    |
    +------ diagnostic.c
    |           |
    |           v
    |       fault_code.c
    |
    +------ memory.c
    |
    +------ file.c
    |
    +------ report.c
```

## Planned Project Structure

```text
automotive_ecu_diagnostic/
│
├── include/
│   ├── ecu.h
│   ├── sensor.h
│   ├── diagnostic.h
│   ├── fault_code.h
│   ├── memory.h
│   ├── file.h
│   └── report.h
│
├── src/
│   ├── main.c
│   ├── ecu.c
│   ├── sensor.c
│   ├── diagnostic.c
│   ├── fault_code.c
│   ├── memory.c
│   ├── file.c
│   └── report.c
│
├── tests/
│   ├── test_sensor.c
│   ├── test_diagnostic.c
│   └── test_fault_code.c
│
├── data/
│   └── fault_history.csv
│
├── build/
│
├── Makefile
└── README.md
```

## Vehicle Parameters

The system will simulate the following vehicle operating parameters:

| Parameter | Data Type | Example |
|---|---|---:|
| Engine temperature | `float` | 105.0 °C |
| Battery voltage | `float` | 12.4 V |
| Engine RPM | `uint32_t` | 2500 |
| Vehicle speed | `float` | 60.0 km/h |

These values are simulated for educational purposes.

## Diagnostic System

The diagnostic module will evaluate sensor readings against configured thresholds.

When an abnormal condition is detected, the system will generate a corresponding diagnostic trouble code.

| DTC | Description |
|---|---|
| P0217 | Engine coolant overtemperature condition |
| P0562 | System voltage low |

The codes are used as educational examples. The simulation does not implement a complete OBD-II diagnostic protocol.

## Technologies & Libraries

### Programming Environment

- Language: C
- Standard: C11
- Compiler: GCC
- Build System: Makefile
- Data Storage: CSV
- Version Control: Git

### C Standard Libraries

| Header | Purpose |
|---|---|
| `<assert.h>` | Unit testing and assertions |
| `<ctype.h>` | Character and command validation |
| `<errno.h>` | Error handling |
| `<limits.h>` | Integer limits |
| `<math.h>` | Mathematical operations and value validation |
| `<stdbool.h>` | Boolean values |
| `<stddef.h>` | NULL and size-related definitions |
| `<stdint.h>` | Fixed-width integer types |
| `<stdio.h>` | Input/output and file operations |
| `<stdlib.h>` | Dynamic memory allocation and random simulation |
| `<string.h>` | String manipulation |
| `<time.h>` | Timestamps and time operations |

## Development Roadmap

The project is planned as a 14-day development exercise.

| Days | Module | Main Focus |
|---|---|---|
| 1 | ECU | Structures, enums, pointers |
| 2–3 | Sensor | Sensor data structures, simulated readings, input validation |
| 4–5 | Diagnostic | Threshold checks and abnormal condition detection |
| 6–7 | Fault Code | DTC creation, searching, and clearing |
| 8 | Memory | Dynamic allocation and fault record management |
| 9–10 | File | CSV persistence and file error handling |
| 11 | Report | ECU status and diagnostic report generation |
| 12 | Application | Command handling and module integration |
| 13 | Testing | Unit tests, boundary conditions, and error cases |
| 14 | Review | Documentation, cleanup, and final verification |

## License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
