<h1 align="center">ESP32 medication dispenser</h1>

<p align="center">A keypad schedule triggers a buzzer and advances a 3D-printed wheel.</p>

<p align="center"><a href="README.md">Português</a> &nbsp;·&nbsp; <a href="videos/demonstracao-dispenser.mp4">Watch demo</a> &nbsp;·&nbsp; <a href="DispenserArduino/DispenserArduino.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Assembly</a> &nbsp;·&nbsp; <a href="docs/testes.md">Tests</a> &nbsp;·&nbsp; <a href="ROADMAP.md">Roadmap</a></p>

<p align="center"><code>ESP32</code> &nbsp; <code>DS1307</code> &nbsp; <code>SG90</code> &nbsp; <code>I²C</code> &nbsp; <code>NVS</code></p>

> **Educational prototype.** Use an empty wheel or mock items. The device cannot confirm dispensing, dose accuracy or ingestion. Do not use it to manage treatment.

## From schedule to motion

In this capstone example, enter `1430#` at 14:29. One minute later the ESP32 reads the DS1307, records the pending step and requests 150° from a starting angle of 180°. The wheel has six 30° advances.

![At 14:30 the ESP32 requests a 30° step on GPIO 25, from 180° to 150°.](assets/servo.svg)

**What happens during a power cut?** On restart, the ESP32 restores the alarm. An unfinished movement blocks automatic advance until manual inspection. There is no position sensor.

## Test without hardware

On Linux with g++ installed, run the [sketch tests](tests/dispenser.cpp) from the repository root.

```sh
sh tests/verificar.sh
```

The simulation covers restarts, cancellation, interrupted motion, end of travel and memory, clock and servo failures. The prototype author approved **all 14 cases** in the [bench checklist](docs/testes.md#matriz-de-casos), T01 through T14.

## Choose a sketch

The [current sketch](DispenserArduino/DispenserArduino.ino) controls the servo and buzzer. The [earlier LED sketch](dispenser/dispenser.ino) clears the schedule after an alert. Open one at a time.

## Hardware and setup

| Component | ESP32 signals |
| --- | --- |
| DS1307 and 16×2 LCD at `0x27` for the display | SDA 21, SCL 22 |
| 4×4 keypad | Rows 23, 19, 18, 5 and columns 17, 16, 4, 2 |
| SG90 servo | GPIO 25 |
| Active buzzer | GPIO 26 |

These are signal assignments. Check voltage compatibility and I²C pull-ups before wiring. Use a suitable servo supply with a common ground. Keep the wheel clear.

Install the ESP32 Arduino core, RTClib, LiquidCrystal_I2C, Keypad and ESP32Servo. Select the matching board, verify the current sketch and open the serial monitor at 115200 baud. The RTC is required. Optional Wi-Fi synchronization uses NTP with a fixed UTC−3 offset. Keep credentials local.

## Run a demonstration

My team built this prototype for our electronics capstone at ETEC. I demonstrated the working dispenser during the project presentation.

[Watch on LinkedIn](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/) · [Open the video on GitHub](videos/demonstracao-dispenser.mp4)

1. Check the clock and wheel alignment. At 14:29, enter `1430#`. Use `*` to clear typed digits. With no digits pending, `C` cancels the saved schedule.
2. Watch for the LCD message, about 30 seconds of beeps and a single 30° advance if travel remains. The keypad is disabled during the alert and while the servo is moving.
3. After the alert, empty the wheel. With no digits pending, press `D` once to move back one position. Wait for motion to finish.

The daily alarm survives a restart. A new time at or before the current minute starts the next day. At 0° the alarm still sounds without further advance.

**Restart behavior.** Preferences stores the schedule, reserved day, target and pending flag together. A restart restores the data without issuing a startup position command. The same scheduled event cannot repeat on an already reserved day. The controller requires a valid clock during the selected minute and skips missed minutes. When upgrading from the earlier servo version, enter the schedule once. Only its saved target index can be migrated.

**Interrupted movement.** If the LCD shows `CONFIRA O DISCO`, automatic movement is blocked. Inspect the empty wheel and check that it can move freely. In this state `D` requests a full return to 180°. Check alignment by eye. There is no position sensor.

The sketch compiled with Arduino-ESP32 2.0.17 for ESP32 Dev Module. LiquidCrystal I2C 1.1.2 declares AVR support and produced a warning. The [test record](docs/testes.md) distinguishes the author’s approval from the automated checks.

The [MIT license](FIRMWARE-LICENSE.md) covers only the original firmware code in the two listed sketches.

<details>
<summary>View the physical prototype, electronics and 3D model</summary>

![Top view of the printed wheel](images/dispenser-atual.jpg)

[Electronics](images/prototipo-eletronico.jpg) · [Blender model](images/modelo-3d-blender.jpg) · [Printed part](images/disco-organizador-3d.jpg)

</details>

## Project notes in Portuguese

[Assembly](docs/montagem.md) · [Test matrix](docs/testes.md) · [Roadmap](ROADMAP.md) · [Contributing](CONTRIBUTING.md) · [Reporting sensitive issues](SECURITY.md) · [Change history](CHANGELOG.md)

---

<p align="center"><a href="https://github.com/ViniciusCavassani">Vinicius Cavassani</a> &nbsp;·&nbsp; <a href="https://github.com/ViniciusCavassani/carrinho-esp32-controle-remoto/blob/main/README.en.md">ESP32 car</a> &nbsp;·&nbsp; <a href="https://github.com/ViniciusCavassani/Dispenser-arduino/issues/new/choose">Open an issue</a></p>
