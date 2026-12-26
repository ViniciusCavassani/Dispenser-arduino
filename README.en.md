<h1 align="center">Automatic medication dispenser</h1>

<p align="center">🟢 <strong>Completed and presented as an electronics capstone</strong></p>

When a reminder goes off, someone using a pill organizer still has to find the right compartment and take out the pills. For our electronics capstone at ETEC Pirituba, my team and I built an automatic dispenser to make that part of the daily routine easier for older adults.

The device combines an audible reminder with a rotating pill organizer. Pills are sorted into separate compartments ahead of time. At the scheduled time, the dispenser sounds an alert and releases the contents of one compartment into a cup at the front. The person can collect what was set aside for that time without having to open the organizer or choose a compartment.

<p align="center"><code>ESP32</code> &nbsp; <code>C++</code> &nbsp; <code>DS1307</code> &nbsp; <code>I²C</code> &nbsp; <code>SG90</code> &nbsp; <code>3D printing</code></p>

<p align="center"><a href="README.md">Português</a> &nbsp;·&nbsp; <a href="videos/demonstracao-dispenser.mp4">Demo</a> &nbsp;·&nbsp; <a href="DispenserArduino/DispenserArduino.ino">Firmware</a> &nbsp;·&nbsp; <a href="docs/montagem.md">Assembly</a> &nbsp;·&nbsp; <a href="docs/testes.md">Tests</a></p>

## How it works

Here is one cycle with the daily alarm set for **2:30 p.m.**

1. **Organizing the wheel.** A 3D-printed wheel sits at the top of the dispenser. Each compartment holds the items for one release. The base supports the contents of the compartments and has an opening directly above the cup.
2. **Setting the time.** Before 2:30 p.m., the user enters `1430` on the keypad and presses `#` to confirm. The LCD shows the saved time. The user can set the alarm directly on the device without a phone.
3. **Sounding the alert and releasing the contents.** At 2:30 p.m., the ESP32 activates the buzzer for about 30 seconds and starts the motor. The wheel turns one position until the next compartment lines up with the opening. Gravity carries the contents into the cup below.
4. **The next day.** The alarm stays set. At 2:30 p.m. the next day, the alert sounds again and the wheel advances to the next compartment. After six steps the wheel reaches the end of its travel. The alarm continues to sound each day, and the wheel must be reset manually.

## Demonstration

The video shows the keypad in use, then moves to the outlet at the front of the prototype. **Around the 19-second mark**, you can see the contents of the compartment drop into the cup.

[Watch on LinkedIn](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/) · [Open the video on GitHub](videos/demonstracao-dispenser.mp4)

<details>
<summary>View the physical prototype, electronics and 3D model</summary>

![Top view of the printed wheel](images/dispenser-atual.jpg)

[Electronics](images/prototipo-eletronico.jpg) · [Blender model](images/modelo-3d-blender.jpg) · [Printed part](images/disco-organizador-3d.jpg)

</details>

## How the circuit controls the wheel

A DS1307 clock keeps local time. The ESP32 compares that time with the stored alarm. Once the clock is set, the dispenser can run offline. If Wi-Fi is configured, the ESP32 can use it to synchronize the clock.

Adjacent compartments are **30° apart**. The C++ program moves the SG90 servo from 180° to 0° in six 30° steps. The diagram shows the first step in the 2:30 p.m. example.

![At 14:30 the ESP32 requests a 30° step on GPIO 25, from 180° to 150°.](assets/servo.svg)

Before moving the wheel, the ESP32 saves the day of the alarm and the target position. This record prevents a second advance if the device restarts during the same minute. If power is lost while the wheel is moving, the display prompts the user to check the wheel manually when power returns.

## Results and lessons

We presented the working dispenser at ETEC Pirituba. The prototype passed all [14 bench tests](docs/testes.md#matriz-de-casos), covering keypad input, wheel movement and restart behavior.

One of the most important parts of the project was matching the motor movement to the geometry of the printed wheel. I learned to relate the angle in the code to the position of each compartment and to check that the items had a clear path through the opening on the physical prototype.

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
