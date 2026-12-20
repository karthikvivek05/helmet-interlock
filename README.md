# HelmetLock

**Can a two-wheeler check for a helmet before a ride begins?** This Arduino proof of concept tests one part of that decision. Two switches represent a rider wearing a helmet and fastening the chin strap. The built-in LED flashes once when both checks pass.

[Watch the controller simulation (MP4)](docs/demo.mp4) · [Read the pitch deck (PDF)](docs/pitch.pdf) · [Open the bench guide](docs/bench.md)

## 1. Theme and problem

**Road safety for two-wheeler riders.** A rider can fasten a helmet to a handlebar or close its buckle while leaving it on the seat. Detecting a nearby helmet or a closed buckle alone misses that distinction. HelmetLock proposes checking for both head presence and a fastened strap before allowing a start.

## 2. Solution overview

The proposal targets two-wheeler manufacturers, delivery fleets and families sharing a vehicle. The [pitch deck](docs/pitch.pdf) describes a paired helmet that sends its identity and sensor readings wirelessly to a vehicle controller. The controller would check those signals at each start attempt.

| Feature | Current proof of concept | Proposed vehicle system |
| --- | --- | --- |
| Helmet inputs | Two wired switches | Wear and chin-strap sensors |
| Identity | No pairing | Authorised helmet over a protected wireless link |
| Decision | Automatic after both inputs hold | Check on a start request |
| Output | LED and D8 logic pulse | Starter permission |
| After permission | Manual reset for another trial | Warn on removal and check again before restart |

**Bench use only.** Keep the circuit disconnected from steering, ignition and starter hardware. The firmware cannot confirm physical unlocking. It never sends a steering-lock command or cuts a running engine.

## 3. How it works

![Two normally open switches connect D2 and D3 to ground. An optional LCD uses A4 and A5. D8 remains disconnected.](docs/wiring.png)

The [Arduino sketch](HelmetInterlock/HelmetInterlock.ino) reads both switches with internal pull-ups. Closing a switch pulls the corresponding pin LOW. The [controller](HelmetInterlock/Interlock.h) applies three timing rules.

1. **Startup** — Both switches must be open together for 300 ms. A switch held closed at reset prevents the test from starting.
2. **Verification** — Both must then stay closed for 1,500 ms. If either opens, timing starts over on the next joint closure.
3. **Permission** — D8 and the built-in LED go HIGH for up to 350 ms. Opening either switch ends the pulse early. After completion or interruption, only a reset starts a new trial.

The LCD and serial monitor report “Pulse sent” or “Pulse stopped”. The pulse represents permission only.

## 4. Setup and run

### Without hardware

From the repository root, use a C++11 compiler to run the assertions and replay the same inputs used in the video.

```sh
c++ -std=c++11 -Wall -Wextra -Werror tests/controller.cpp -o /tmp/helmet-test
/tmp/helmet-test
c++ -std=c++11 tests/demo.cpp -o /tmp/helmet-demo
/tmp/helmet-demo > /tmp/helmet-demo.csv
awk -F, 's!=$4 {print;s=$4}' /tmp/helmet-demo.csv
```

Expect `All interlock tests passed` and the [recorded state transitions](docs/transitions.csv). [The demo program](tests/demo.cpp) samples simulated inputs every 10 ms. No datasets, accounts or trained models are required.

### With an Arduino Uno R3

1. With USB unplugged, wire one switch between D2 and GND and another between D3 and GND. Leave D8 open. For the optional LCD, connect SDA to A4, SCL to A5, VCC to 5V and GND to GND.
2. Install Arduino AVR Boards 1.8.8 and Bill Perry’s **hd44780** library 1.3.2 in Arduino IDE. The sketch needs the library even without a display.
3. Connect USB, open [HelmetInterlock.ino](HelmetInterlock/HelmetInterlock.ino), select Arduino Uno and the correct port, then upload. Open Serial Monitor at 9600 baud.
4. Start with both switches open. Close just one and check that the LED stays off. Close both for two seconds and look for one brief flash. Release both and try again to verify that a second flash requires reset.

See the [bench guide](docs/bench.md) for command-line builds, reset behavior and electrical limitations.

## 5. Data or components

These are **planning allowances in Indian rupees**, excluding shipping and a computer. The estimate covers the wired demonstrator. It excludes a helmet, real wear sensors, wireless hardware and any vehicle actuator.

| Part | Quantity | Budget (₹) |
| --- | ---: | ---: |
| Uno R3 compatible board | 1 | 550 |
| Normally open switches | 2 | 30 |
| Breadboard | 1 | 90 |
| Jumper wire set | 1 | 60 |
| USB data cable | 1 | 100 |
| **LED demo** | | **830** |
| Optional 16×2 I²C LCD | 1 | 200 |
| **With display** | | **1,030** |

[Download the editable parts list](docs/parts.csv)

## 6. Results

The [controller tests](tests/controller.cpp) passed locally. [GitHub Actions](https://github.com/karthikvivek05/helmet-interlock/actions/runs/50657284176) also compiled the Uno sketch and ran the tests. All timings below come from simulated timestamps.

| Condition | Observed controller behavior |
| --- | --- |
| Both switches closed for 5 seconds at boot | Remained in startup check |
| Either switch alone | No pulse |
| Input lost after 1,499 ms | Verification cancelled |
| Both active from 5,600 ms in the replay | Pulse began at 7,100 ms and ended at 7,450 ms |
| Head input lost 1 ms into a pulse | Pulse stopped at the next sample |
| Inputs closed again after completion | No second pulse |
| 32-bit millisecond counter rolled over | Timing assertions passed |

**Where it fails.** Two grounded inputs after startup can mimic a worn helmet. A stalled processor could hold the output high. The tests do not measure physical sensor accuracy, weather resistance, mechanical reliability or rider compliance. Physical testing remains open.

## 7. Demo and pitch links

- [22-second software demo](docs/demo.mp4) — Half-speed replay of the controller, including a failed attempt and one successful pulse. Download the MP4 if GitHub does not preview it.
- [13-slide hackathon pitch](docs/pitch.pdf) — Problem, proposed wireless architecture, target riders and pilot plan.
- [Hardware concept reference](docs/concept-reference.jpg) — The supplied image illustrates a handle-lock setup. Its actuator and LCD message differ from this LED demo. No verified build photograph or physical demo recording is available yet.

## 8. Team

**Joyal Jaison · Karthik Vivek · Sreejith S.**

The team shares credit for the HelmetLock concept, system design, firmware proof of concept, testing and pitch.
