# RPi Zero 2W Motor Test (Temporary)

Temporary hardware bring-up code for testing brushed motors + MOSFETs on a **Raspberry Pi Zero 2W**.

This folder is **only for temporary testing**. It is not part of the main Flix ESP32 firmware.

## Wiring (important)

- Use a logic-level N-channel MOSFET (e.g. 100N03A / IRLZ44N) between motor and GND.
- **Never** drive a motor directly from a GPIO.
- Motor power must come from the battery / external supply (common ground with Pi).
- Add a flyback diode across each motor.
- **Remove propellers** before any test.

### Suggested pins

| Motor       | GPIO | Physical pin |
|-------------|------|--------------|
| Front Left  | 12   | 32           |
| Front Right | 13   | 33           |
| Rear Left   | 18   | 12           |
| Rear Right  | 19   | 35           |

## Requirements

```bash
sudo apt update
sudo apt install pigpio libpigpio-dev
```

## Build & run

```bash
# Start pigpio daemon (once per boot)
sudo pigpiod

# Compile
g++ -o motor_test motor_test.cpp -lpigpio -lrt -lpthread

# Interactive
sudo ./motor_test

# Single motor
sudo ./motor_test fl
sudo ./motor_test all
```

## Notes

- PWM: 20 kHz, range 0-1000, default test duty 25%.
- Always power motors from battery, never from the Pi USB/5V rail.
- Stop everything with `stop` or by exiting the program.
