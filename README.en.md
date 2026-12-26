<h1 align="center">Automatic medication dispenser</h1>

<p align="center">🟢 <strong>Completed and presented as an electronics capstone</strong></p>

My team at ETEC Pirituba and I built a prototype to help older adults follow a medication schedule. At the selected time, the ESP32 sounds a reminder and rotates the wheel to bring the compartment to the opening.

<p align="center"><code>ESP32</code> &nbsp; <code>C++</code> &nbsp; <code>DS1307</code> &nbsp; <code>I²C</code> &nbsp; <code>SG90</code> &nbsp; <code>3D printing</code></p>

<p align="center"><a href="README.md">Português</a> &nbsp;·&nbsp; <a href="videos/demonstracao-dispenser.mp4">Demo</a> &nbsp;·&nbsp; <a href="DispenserArduino/DispenserArduino.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Assembly</a> &nbsp;·&nbsp; <a href="docs/testes.md">Tests</a></p>

## Features

- **Scheduling.** The keypad sets a daily alarm and the LCD shows the time.
- **Sound and motion.** The buzzer sounds for about 30 seconds. The servo advances the wheel in 30° steps until it reaches the end of its travel.
- **Timekeeping and storage.** A DS1307 keeps time. The ESP32 saves the schedule and can synchronize the clock over Wi-Fi.
- **Restart recovery.** The firmware prevents a repeated step for the same event and requests a manual check after an interrupted movement.

## Demonstration

[Watch on LinkedIn](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/) · [Open the video on GitHub](videos/demonstracao-dispenser.mp4)

<details>
<summary>View the physical prototype, electronics and 3D model</summary>

![Top view of the printed wheel](images/dispenser-atual.jpg)

[Electronics](images/prototipo-eletronico.jpg) · [Blender model](images/modelo-3d-blender.jpg) · [Printed part](images/disco-organizador-3d.jpg)

</details>

![At 14:30 the ESP32 requests a 30° step on GPIO 25, from 180° to 150°.](assets/servo.svg)

In this example, the 14:30 alarm triggers the first of six steps, from 180° to 150°.

## Results and lessons

I demonstrated the working prototype at ETEC and approved all [14 cases in the bench checklist](docs/testes.md#matriz-de-casos). The project combined C++ programming, electronics and 3D modeling. Integrating the servo with the wheel taught me how to relate a commanded angle to the alignment of each compartment.

> **Educational prototype.** Use an empty wheel or mock items. The device cannot confirm dispensing, dose accuracy or ingestion. Do not use it to manage treatment.

## Technical documentation

[Wiring](docs/montagem.md) · [Operation and troubleshooting](docs/operacao.md) · [Tests and simulation](docs/testes.md)

<details>
<summary>Setup, demonstration and restart behavior</summary>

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

1. Check the clock and wheel alignment. At 14:29, enter `1430#`. Use `*` to clear typed digits. With no digits pending, `C` cancels the saved schedule.
2. Watch for the LCD message, about 30 seconds of beeps and a single 30° advance if travel remains. The keypad is disabled during the alert and while the servo is moving.
3. After the alert, empty the wheel. With no digits pending, press `D` once to move back one position. Wait for motion to finish.

The daily alarm survives a restart. A new time at or before the current minute starts the next day. At 0° the alarm still sounds without further advance.

**Restart behavior.** Preferences stores the schedule, reserved day, target and pending flag together. A restart restores the data without issuing a startup position command. The same scheduled event cannot repeat on an already reserved day. The controller requires a valid clock during the selected minute and skips missed minutes. When upgrading from the earlier servo version, enter the schedule once. Only its saved target index can be migrated.

**Interrupted movement.** If the LCD shows `CONFIRA O DISCO`, automatic movement is blocked. Inspect the empty wheel and check that it can move freely. In this state `D` requests a full return to 180°. Check alignment by eye. There is no position sensor.

</details>

The [MIT license](FIRMWARE-LICENSE.md) covers only original code in the two listed firmware files.
