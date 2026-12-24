# DELTA ROBOT
### A low-cost, three-servo parallel robot prototype for pick-and-place exploration

A Design Thinking Laboratory project developed as a classroom-scale working prototype. The repository brings together the team's design process, engineering concept, interactive 3D visualization, ESP32 firmware and prototype demonstration.

**Project stage:** Semester 1 cardboard prototype  
**Controller:** ESP32-WROOM-32  
**Actuation:** 3 × SG90 servo motors  
**Display:** SSD1306 I²C OLED  
**Next stage:** CAD redesign and 3D-printed mechanical prototype in Semester 2

---

## Project showcase

### Working prototype

The final prototype is a cardboard Delta Robot with three servo-driven upper arms, paired lower connecting rods and a triangular moving platform.

**Working demonstration video**

<video controls width="100%" src="media/VID-20261221-WA0013.mp4">Your browser does not support embedded video. Open the MP4 from the media folder.</video>

The player is wired to the intended asset path. Upload the provided `VID-20261221-WA0013.mp4` as `media/VID-20261221-WA0013.mp4` to make it playable in the repository.

### Interactive 3D model

[Open the standalone 3D model](3d-model/index.html)

### Project presentation

The original mobile-friendly presentation includes the project overview, design-thinking process, dimensions, electronics, working principle, limitations, future development and 3D simulation. The presentation HTML is supplied separately and must be uploaded as `presentation/Delta_Robot_Presentation_Mobile.html` to enable the repository link.

---

## Design Thinking journey

The project is organised around the same sequence used by the team:

1. **Introduction** — Delta Robot structure, working principle, advantages and industrial applications.
2. **Empathise** — three stakeholder personas and their empathy maps.
3. **Ideate** — application brainstorming, components, system block diagram and sorting concepts.
4. **Define** — four problem statements, 4W analysis, target users, user needs, pain points, Point of View, How Might We and final problem statement.
5. **Prototype** — cardboard frame, three-servo linkage, ESP32 control, OLED status and expo demonstration.

### Empathise

The three personas represent:
- Tejas — business owner / manufacturing stakeholder.
- Sathyanathan — Professor and HOD, Robotics and AI.
- Keerthi — industrial robotics technical lead.

### Original Design Thinking charts

The README gallery is connected to the original chart assets. Upload the corresponding photographs to the paths below to display them here.

| Chart | Asset path |
|---|---|
| Introduction poster | `media/design-thinking/delta-robot-introduction-poster.jpg` |
| Empathise personas | `media/design-thinking/empathise-personas-chart.jpg` |
| Ideate / block diagram | `media/design-thinking/ideate-block-diagram.jpg` |
| Project ideas / components | `media/design-thinking/project-ideas-components.jpg` |
| Define phase screenshots | `media/design-thinking/define-*.png` |

### Ideate

The team explored colour sorting, food packaging, pharmaceutical sorting, AI-assisted quality inspection, PCB pick-and-place, waste segregation, fruit sorting, parcel sorting, bottle-cap inspection, food decoration and warehouse sorting.

Proposed intelligent sorting flow:

`Camera → Computer vision / AI → ESP32 → Servo control → Delta Robot + end effector → Sorting bins`

Computer vision, AI classification, adaptive gripping and automatic bin sorting are proposed future extensions, not completed features of the current cardboard model.

### Define

Four problem areas were evaluated:
- Lack of practical learning resources.
- Product damage during handling.
- Time-consuming product changeovers.
- Complex maintenance and fault diagnosis.

**Selected Point of View:** Small-scale manufacturing machine operators need an affordable, easy-to-operate and adaptable Delta Robot because frequent product changes, complicated controls, unsuitable gripping force and difficult fault identification can interrupt production and reduce operational efficiency.

**How Might We:** How might we design an affordable and user-friendly Delta Robot for small-scale manufacturing that simplifies pick-and-place, enables quick end-effector changes, adapts gripping to different products and provides understandable diagnostics?

**Final problem statement:** Develop a modular and user-friendly Delta Robot for small-scale manufacturing industries that reduces changeover complexity, simplifies operation and troubleshooting, and handles different products with suitable gripping force.

---

## Mechanical concept and nominal dimensions

| Element | Project value |
|---|---:|
| Base / upper plate | 245 × 250 mm (provisional envelope) |
| Frame height | 350 mm |
| Upper servo arms | 90 mm pivot-centre length |
| Lower connecting rods | 147 mm pivot-centre length; 2 per arm |
| Moving platform | Equilateral triangle, 80 mm side |
| Servo mounting P1 | (120, 15) mm |
| Servo mounting P2 | (225, 170) mm |
| Servo mounting P3 | (30, 195) mm |
| Actuators | 3 × SG90 |

The drawing contains provisional and assumed values. Verify the physical prototype and reconcile drawing differences before manufacturing CAD parts.

## Electronics and firmware

| Component | Role |
|---|---|
| ESP32-WROOM-32 | Main controller and Wi-Fi access point |
| 3 × SG90 | Three arm actuators |
| SSD1306 OLED | Mode and servo-status display |
| HX-2S-D20 BMS | 2-cell battery-pack protection |
| LM2596 buck converter | Regulated DC step-down |
| 2 × 18650 cells | 2S battery pack, 7.4 V nominal |

### Firmware functions documented in the supplied sketch

- ESP32 Wi-Fi access point and mobile browser control page.
- Manual direction jog: left, right, up, down, vertical up and vertical down.
- Automatic direction demonstration.
- STOP and return-to-centre controls.
- OLED status display.
- ArduinoOTA and browser-based firmware update.

**Original source code:** The exact `deltacode.txt` supplied for this project is intended to be committed as [`firmware/delta_robot_controller.ino`](firmware/delta_robot_controller.ino). The firmware source upload is still pending. Before publishing, replace the example Wi-Fi and ArduinoOTA passwords in the sketch with your own private values; do not publish real credentials.

**Important:** The supplied sketch describes the horizontal direction mixing as provisional demonstration logic, not validated geometric inverse kinematics. SG90 travel is limited in software to 90–180 degrees; a requested 200-degree endpoint is not achievable on the assumed SG90 range. Confirm servo directions and safe mechanical limits before connecting the linkage.

## Semester 2 development

The next stage is to:
- Measure the physical prototype and establish a consistent CAD datum.
- Create a parametric CAD assembly and dimensioned drawings.
- 3D-print the frame, servo mounts, arms and moving platform.
- Refine joints, rods, stiffness and alignment.
- Validate kinematics, calibration, workspace and collision limits.
- Investigate interchangeable grippers, camera-based classification and application-specific sorting.
- Evaluate performance using measured payload, repeatability, accuracy and cycle-time data.

---

## Repository navigation

| Folder / file | Contents |
|---|---|
| `3d-model/` | Standalone interactive 3D model |
| `firmware/` | ESP32 firmware and setup notes |
| `presentation/` | Original presentation HTML (upload pending) |
| `media/` | Design-thinking charts, prototype photos and working video (binary upload pending) |
| `docs/technical-project-report.md` | Detailed engineering reference and validation notes |

## Team and acknowledgement

Developed as a Design Thinking Laboratory activity and presented at a class-level expo. The team acknowledges the guidance of **Satyanadhan Sir, Head of the Department of Robotics and Autonomous Systems**.

---

*This repository distinguishes implemented prototype functions from proposed future features. Industrial performance, payload, repeatability and accuracy should only be claimed after controlled testing.*
