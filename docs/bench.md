# Helmet interlock • Arduino Uno R3

A bench demonstration of a helmet requirement for a handle lock. Two switches simulate head presence and chin buckle closure. The Uno lights its built-in LED and sends one release pulse on D8. A 16×2 LCD and the serial monitor show progress.

**Keep this off a vehicle.** Use the LED for the first build. A steering lock engaging in motion can cause loss of control. This sketch has no speed input, ignition authorization, mechanical position feedback or independent safety circuit. It cannot verify who is wearing the helmet or whether the latch opened. Never use a mechanism that locks when power drops. See [UN Regulation 62, general specifications](https://eur-lex.europa.eu/eli/reg/2013/62/oj/eng) for steering-lock safety context.

## Bench wiring

Use a USB-powered Uno R3, two normally open switches and jumper wires. The display is optional. The [Uno pinout](https://docs.arduino.cc/static/c57a658e0f7afad334f6f73e82dfd83d/A000066-full-pinout.pdf) shows the headers.

| Uno | Connect to |
| --- | --- |
| D2 | Head switch to GND, closed when present |
| D3 | Buckle switch to GND, closed when fastened |
| A4 / A5 | Optional 5 V HD44780 I²C backpack SDA / SCL respectively |
| 5V / GND | LCD VCC / GND |
| D8 | Leave disconnected for LED testing. Optional active-HIGH 5 V logic module input with common ground and 10 kΩ pull-down to GND for reset |
| Built-in LED | Mirrors D8 during the sketch. Ignore bootloader flashes during reset |

Both inputs use internal pull-ups. An open wire reads inactive. A short to ground after startup can mimic a closed switch. Use dry contacts or compatible active-low open-collector outputs. Test on a fixture without altering a protective helmet.

The photo does not identify the actuator or driver. D8 is a logic signal only. Never connect a motor, bare relay coil, solenoid or vehicle supply directly to the Uno. An active-low module would invert the behavior. A hobby servo or reversing DC motor requires a different driver or control signal. For a separate bench latch, verify its electrical ratings, protection, independent pulse limit and mechanical retention before selecting a driver. The 350 ms demo pulse is arbitrary.

## Run the demo

1. In Arduino IDE install Arduino AVR Boards and the **hd44780** library by Bill Perry, even if omitting the LCD. Open [HelmetInterlock.ino](../HelmetInterlock/HelmetInterlock.ino), select Arduino Uno and the USB port, then upload.
2. Open Serial Monitor at 9600 baud. Leave both switches open for at least 300 ms after startup. A closed switch at boot keeps the startup check active.
3. Close one switch. The LED should stay off. Close both for less than 1.5 seconds and release one. The waiting prompt returns.
4. Hold both closed for 1.5 seconds. Expect a single 350 ms flash and “Pulse sent”. Opening either switch during the flash cuts it short and displays “Pulse stopped”.
5. Open and close the switches again. No second pulse should occur. Reset with both open to repeat. Power cycling also resets the controller. There is no lock output.

Timing uses sampled inputs and millis(). A hung processor could hold D8 high. The display reports commands only.

## Reproduce the checks

From the repository root with Arduino CLI and a C++11 compiler installed, run

```sh
c++ -std=c++11 -Wall -Wextra -Werror tests/controller.cpp -o /tmp/helmet-test && /tmp/helmet-test
arduino-cli core update-index
arduino-cli core install arduino:avr@1.8.8
arduino-cli lib install hd44780@1.3.2
arduino-cli compile --fqbn arduino:avr:uno HelmetInterlock
```

GitHub Actions runs both checks. Tests cover startup, single inputs, interrupted detection, pulse duration, cancellation, one-shot behavior and timer rollover. Hardware must be checked separately.
