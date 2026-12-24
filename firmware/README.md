# Firmware folder

The project firmware supplied in the conversation is an ESP32 Arduino sketch with:

- ESP32-WROOM-32 controller.
- Servo outputs P1/P2/P3 on GPIO 18/19/23.
- SSD1306 I²C OLED on SDA 21 and SCL 22.
- Wi-Fi access point and browser-based manual controls.
- Automatic direction demonstration.
- ArduinoOTA and browser firmware update.

## Source file status

The original `deltacode.txt` has not yet been committed as an `.ino` file. Add the reviewed source as `delta_robot_esp32.ino` in this folder before treating the repository as a complete firmware archive.

## Credentials

Before committing firmware to a public repository, replace any Wi-Fi or OTA passwords with non-secret placeholders and set private credentials locally. Never publish real network passwords.

## Engineering caveat

The supplied sketch describes its servo mixing as provisional demonstration logic, not validated geometric inverse kinematics. The nominal vertical-UP request of 200° is capped at 180° in software; SG90 travel must be calibrated and mechanically verified. Test servo direction and travel with the linkage disconnected.
