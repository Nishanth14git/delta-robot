# Delta Robot — Engineering Project

An academic prototype of a three-actuator parallel Delta robot for pick-and-place demonstrations and future automated sorting applications.

## Start here

- **Formal technical report:** [Read the project report](docs/technical-project-report.md)

- **Interactive 3D model:** [Open the standalone model](3d-model/index.html)
- **Firmware:** [ESP32 controller source](firmware/delta_robot_esp32.ino)
- **Engineering drawing:** supplied assembly drawing is the reference for the nominal dimensions below.
- **Project concepts:** automated colour sorting, food packaging, pharmaceutical package sorting, AI-based quality inspection and PCB component placement.

## Prototype specification

| Parameter | Nominal value |
|---|---:|
| Base / upper plate | 245 × 250 mm (provisional) |
| Frame height | 350 mm |
| Plate thickness | 6 mm (drawing assumption) |
| Vertical supports | 3, 80 mm wide × 6 mm thick (assumed) |
| Upper servo arm, pivot-to-centre | 90 mm |
| Lower connecting rods, pivot-to-centre | 147 mm (2 rods per arm) |
| Moving platform | Equilateral triangle, 80 mm side |
| Actuators | 3 × SG90 servo motors |
| Controller | ESP32-WROOM-32 |
| Display | SSD1306 OLED, 0.96 in, I²C, 128 × 64 |
| Battery | 2 × 18650 cells, 2S (7.4 V nominal) |
| Battery protection | HX-2S-D20 BMS |
| DC conversion | LM2596 buck converter (7.4 V to 5 V nominal) |

## Control and electronics overview

The ESP32 is the main controller. Three servo signal outputs are assigned to GPIO 18, 19 and 23. The OLED uses I²C (SDA GPIO 21, SCL GPIO 22). The BMS protects the 2-cell series battery pack; the buck converter provides a regulated supply rail. Servo power must come from a suitably rated regulated supply, with a common ground between the servo supply and ESP32. Do not power the servos from the ESP32 3.3 V pin.

## Software

The firmware provides a Wi-Fi access point, browser-based manual jogging, a direction demo sequence, OLED status, ArduinoOTA and browser-based firmware update. The supplied sketch explicitly describes its current direction mixing as provisional demonstration logic, **not validated geometric inverse kinematics**. Validate servo neutral, direction, travel limits and mechanical clearances with the linkage disconnected before powered mechanical testing.

## Important engineering verification

- The assembly drawing labels the base envelope as provisional; measure the physical plate.
- Confirm the three servo pivot coordinates, servo horn geometry, lower-rod pivot spacing and platform attachment coordinates on the actual prototype.
- The drawing lists servo mounting coordinates P1 (120, 15), P2 (225, 170), P3 (30, 195) mm; check these against the actual plate datum before using them in CAD.
- SG90 servos are commonly treated as approximately 0–180° devices. A requested 200° endpoint is not a valid assumed SG90 travel; firmware must respect the calibrated safe range.
- The standalone 3D page is an explanatory visualization, not a dimensionally certified CAD assembly or a substitute for calibration.

## Proposed application workflow

Camera / webcam → computer vision classification → ESP32 command interface → three-servo Delta mechanism + gripper → destination bins (e.g. colour classes or reject bin).

Potential applications include fruit and object colour sorting, food packaging, pharmaceutical package handling, PCB component placement, panel sorting, bottle-cap inspection and quality inspection. These are proposed future applications; they are not all demonstrated by the current prototype.

## Repository layout

- `3d-model/` — standalone interactive 3D model.
- `firmware/` — ESP32 sketch.
- `docs/` — engineering notes and project information.
- `media/` — project photographs and demonstration media (to be added).

## Safety and scope

This is a student prototype. Treat the model and dimensions as provisional until physically measured. Use an appropriately rated regulated servo supply, verify polarity and common ground, and keep hands clear of moving linkages during testing.
