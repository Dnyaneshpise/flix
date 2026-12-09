# Flix Firmware – High Level Design (HLD)

This document describes the overall architecture and control flow of the Flix firmware.

## Architecture Overview

Flix uses a **classic single-threaded Arduino architecture** optimized for real-time flight control.

- One main loop running at approximately **1000 Hz**
- Critical flight path is kept short and predictable
- Data flows through carefully chosen global variables
- Secondary systems (console, MAVLink, logging, etc.) run in the same loop but must not block for long

## Main Control Flow

```mermaid
flowchart TD
    Start([Power On]) --> Setup[setup]
    Setup --> Loop[loop ~1000 Hz]

    subgraph Critical["Critical Flight Path"]
        direction TB
        A["1. readIMU()"] --> B["2. step()  (t, dt)"]
        B --> C["3. readRC()"]
        C --> D["4. estimate()"]
        D --> E["5. control()"]
        E --> F["6. sendMotors()"]
    end

    Loop --> Critical
    Critical --> Support

    subgraph Support["Support Systems"]
        direction TB
        G[loopConsole]
        H[loopMavlink]
        I[loopPower]
        J[loopLED]
        K[loopLog]
        L[syncParameters]
    end

    Support --> Loop
```

## Key Components

| Module | File | Responsibility |
|--------|------|----------------|
| Entry point | `flix.ino` | `setup()` + main `loop()` |
| Sensors | `imu.ino` | Read gyro + accelerometer, calibration |
| Timing | `time.ino` | Maintain `t` and `dt` |
| Pilot inputs | `rc.ino` | RC / gamepad / phone commands |
| Estimation | `estimate.ino` | Complementary filter → attitude |
| Control | `control.ino` | Cascade PID (attitude → rate → torque) |
| Actuators | `motors.ino` | Motor mixing + PWM output |
| Communication | `mavlink.ino` | QGroundControl / pyflix |
| CLI | `console.ino` | Command line interface |
| Parameters | `parameters.ino` | Tunable parameters stored in flash |

## Data Flow Philosophy

Instead of complex messaging, Flix uses **global variables** for data exchange between modules:

- `gyro`, `acc` → produced by `readIMU()`
- `t`, `dt` → produced by `step()`
- `attitude`, `rates` → produced by `estimate()`
- `controlRoll/Pitch/Yaw/Throttle` → produced by `readRC()`
- `motors[4]` → produced by `control()`, consumed by `sendMotors()`

This design is intentional for a small real-time system: low overhead, easy to debug, and fully visible.

## Design Principles

1. **Predictability** – Single thread, no RTOS scheduling surprises
2. **Speed** – Critical path stays under ~1 ms
3. **Simplicity** – Easy to understand and modify for educational purposes
4. **Modularity** – Each subsystem lives in its own `.ino` file

---

*This HLD was created as part of studying the Flix codebase.*
