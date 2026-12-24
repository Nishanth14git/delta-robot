# ESP32 firmware

The project uses an ESP32-WROOM-32 / ESP32 Dev Module to control three SG90 servo motors and an SSD1306 I²C OLED.

## Main source file

The original sketch supplied by the team is named `deltacode.txt`. Preserve that source when adding it to this folder, and name the Arduino IDE version:

`delta_robot_controller.ino`

**Upload status:** The source file is present in the project attachments but has not yet been committed to this repository. Upload the original file; do not replace it with a shortened example.

## Documented functions

- Wi-Fi access point and mobile browser interface.
- Manual direction jogging and automatic direction demonstration.
- STOP and return-to-centre actions.
- OLED status display.
- ArduinoOTA and browser-based Web OTA.

## Pin reference

| Function | ESP32 GPIO |
|---|---:|
| Servo P1 | 18 |
| Servo P2 | 19 |
| Servo P3 | 23 |
| OLED SDA | 21 |
| OLED SCL | 22 |

## Arduino IDE libraries

- ESP32 board package
- ESP32Servo
- Adafruit GFX Library
- Adafruit SSD1306

## Important implementation note

The supplied sketch explicitly describes its direction mixing as provisional demonstration logic, not validated Delta Robot inverse kinematics. Do not treat its directional commands as calibrated Cartesian positioning. Verify servo neutral, direction, physical limits, linkage clearance and power wiring before testing the assembled mechanism.

The SG90 assumed travel is approximately 0–180 degrees. A 200-degree requested endpoint must not be commanded as a physical target. The source sketch clamps the software command to 180 degrees; actual safe travel may be lower and must be calibrated.

Servo motors require a suitable regulated supply. Do not power them from the ESP32 3.3 V pin. Maintain a common ground between servo supply and controller.
