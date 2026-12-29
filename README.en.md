# Automatic medication dispenser

[Português](README.md) · [Video](videos/demonstracao-dispenser.mp4) · [Firmware](DispenserArduino/DispenserArduino.ino) · [Assembly](docs/montagem.md) · [Tests](docs/testes.md)

For our electronics capstone at ETEC Pirituba, my team and I built a prototype to help older adults find the pills set aside for a scheduled time. When the alarm sounds, a 3D-printed wheel turns and releases the contents of one compartment into a cup at the front of the device.

## From alarm to movement

The user sets a daily alarm on the keypad. The ESP32 compares the saved time with the DS1307 clock. When they match, the buzzer sounds for about 30 seconds and the SG90 servo turns the wheel **30°**, the angle between adjacent compartments.

![At 14:30 the ESP32 commands the first servo step from 180° to 150°.](assets/servo.svg)

_The [demo video](https://www.linkedin.com/feed/update/urn:li:activity:7533497085820751872/) shows the contents dropping into the cup about 19 seconds in._

> **Educational prototype.** Use an empty wheel or mock items. The device cannot confirm dispensing, dose accuracy or ingestion. Do not use it to manage treatment.

## Technical documentation

We presented the working prototype at ETEC Pirituba. It passed all [14 bench tests](docs/testes.md#matriz-de-casos), including keypad input, wheel movement and restart behavior.

<details>
<summary>Prototype photos and 3D model</summary>

<a href="videos/demonstracao-dispenser.mp4"><img width="380" src="images/dispenser-atual.jpg" alt="Top view of the 3D-printed wheel and its central servo"></a>

[Blender model](images/modelo-3d-blender.jpg) · [3D-printed wheel](images/disco-organizador-3d.jpg) · [Breadboard circuit](images/prototipo-eletronico.jpg)

</details>

<details>
<summary>Hardware and setup</summary>

The [current sketch](DispenserArduino/DispenserArduino.ino) controls the servo and buzzer. The [earlier LED sketch](dispenser/dispenser.ino) clears the schedule after an alert. Open one at a time.

| Component | ESP32 signals |
| --- | --- |
| DS1307 and 16×2 LCD at `0x27` for the display | SDA 21, SCL 22 |
| 4×4 keypad | Rows 23, 19, 18, 5 and columns 17, 16, 4, 2 |
| SG90 servo | GPIO 25 |
| Active buzzer | GPIO 26 |

These are signal assignments. Check voltage compatibility and I²C pull-ups before wiring. Use a suitable servo supply with a common ground. Keep the wheel clear.

Install the ESP32 Arduino core, RTClib, LiquidCrystal_I2C, Keypad and ESP32Servo. Select the matching board, verify the current sketch and open the serial monitor at 115200 baud. The RTC is required. Optional Wi-Fi synchronization uses NTP with a fixed UTC−3 offset. Keep credentials local.

</details>

<details>
<summary>Daily alarm and wheel travel</summary>

Once the clock is set, the prototype can run offline. Wi-Fi clock synchronization is optional.

1. Check the clock and the alignment of the empty wheel. At 14:29, enter `1430#`. Use `*` to clear typed digits. With no digits pending, `C` cancels the saved schedule.
2. Watch for the LCD message, about 30 seconds of beeps and a single 30° advance if travel remains. The keypad is disabled during the alert and while the servo is moving.
3. After the alert, empty the wheel. With no digits pending, press `D` once to move back one position. Wait for motion to finish.

The daily alarm survives a restart. A new time at or before the current minute starts the next day. After six steps the servo reaches 0°. The alarm continues to sound each day, but the wheel must be reset manually before it can advance again.

</details>

<details>
<summary>Restart behavior and firmware tests</summary>

Before moving the motor, the ESP32 saves the schedule, day, target position and pending flag together in `Preferences`. A restart restores the data without issuing a startup position command. The same scheduled event cannot repeat on an already reserved day. The controller requires a valid clock during the selected minute and skips missed minutes. When upgrading from the earlier servo version, enter the schedule once. Only its saved target index can be migrated.

**Interrupted movement.** If the LCD shows `CONFIRA O DISCO`, automatic movement is blocked. Inspect the empty wheel and check that it can move freely. In this state `D` requests a full return to 180°. Check alignment by eye. There is no position sensor.

The [C++ simulation](docs/testes.md#simulação-no-computador) checks firmware commands. Wheel position and alignment with the opening are checked on the bench.

</details>

[Components and pinout](docs/montagem.md#ligações-do-firmware) · [Operation and troubleshooting](docs/operacao.md) · [Simulation](tests/dispenser.cpp)
