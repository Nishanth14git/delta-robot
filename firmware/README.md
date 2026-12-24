# ESP32 Delta Robot firmware

Main Arduino sketch: [delta_robot_controller.ino](delta_robot_controller.ino)

## Configure private passwords before compiling

1. Copy [secrets.example.h](secrets.example.h) into this same folder and rename the copy to `secrets.h`.
2. Open `secrets.h` and replace both placeholder strings:
   - `WIFI_AP_PASSWORD`: Wi-Fi access-point password (at least 8 characters).
   - `DELTA_OTA_PASSWORD`: a separate, strong OTA password.
3. Keep `secrets.h` private. The repository's root `.gitignore` excludes it.
4. Compile and upload the sketch to the ESP32. The running board will keep its previous credentials until the updated firmware is flashed.

Do not put real passwords in source files, screenshots, presentations, serial logs or public commits. If an earlier password was published, stop using it and replace it on the device.

## Documented functions

- ESP32 Wi-Fi access point and mobile browser interface.
- Manual direction jogging and automatic direction demonstration.
- STOP and return-to-centre actions.
- SSD1306 OLED status display.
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
