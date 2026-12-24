# Delta Robot Prototype
## Design, Development and Demonstration Report

**Course activity:** Design Thinking Laboratory  
**Project stage:** Semester 1 — working cardboard prototype  
**Demonstration:** Class-level project expo  
**Department:** Robotics and Autonomous Systems  
**Project mentor:** Satyanadhan, Head of the Department of Robotics and Autonomous Systems  
**Repository:** [Nishanth14git/delta-robot](https://github.com/Nishanth14git/delta-robot)

---

## Abstract

This report documents the conception, mechanical construction and electronic control of a three-actuator Delta robot prototype developed as part of a Design Thinking Laboratory activity. The Semester 1 implementation uses a cardboard structural model to demonstrate the arrangement of the upper arms, paired lower connecting rods and triangular moving platform. An ESP32-WROOM-32 controller provides the control interface for three SG90 servo motors, while an SSD1306 OLED provides basic status information.

The project was developed to explore the principles of parallel robotic mechanisms and their potential use in repetitive pick-and-place and sorting tasks. The prototype was presented at a class-level project expo. The current model is an educational proof of concept; industrial performance, repeatability, payload, cycle time and positional accuracy have not yet been established through formal testing.

The next development phase, planned for Semester 2, is to create a measured CAD assembly, manufacture selected components using 3D printing, validate the mechanism and progressively investigate application-oriented automation.

## 1. Introduction

The Delta Robot project was undertaken as a Design Thinking Laboratory activity to explore how a parallel robotic mechanism can support pick-and-place operations. The team began by examining user needs and practical challenges in small-scale manufacturing, generated application concepts, defined a focused problem statement and developed a working cardboard prototype.

The Semester 1 outcome is an educational proof of concept built around three SG90 servo motors, an ESP32-WROOM-32 controller and a triangular moving platform connected through paired lower rods. The prototype was demonstrated at the class-level project expo. The project is documented below in the same sequence as the design-thinking process: introduction, empathise, ideate, define and final prototype.

### 1.1 Project aim

To develop an affordable, modular and user-friendly Delta Robot prototype that demonstrates pick-and-place movement and provides a foundation for future adaptation to different products and gripping tools.

### 1.2 Project objectives

- Construct a compact three-servo parallel-linkage demonstrator using accessible materials.
- Understand the function of the upper arms, paired lower rods and moving platform.
- Integrate servo actuation with an ESP32 controller.
- Explore manual and automatic demonstration control.
- Provide basic operating feedback through an OLED display.
- Document the design assumptions, dimensions and limitations.
- Establish a measured CAD and 3D-printing development plan for Semester 2.

## 2. Design Thinking Process

### 2.1 Empathise — understanding the stakeholders

The Empathise phase considered three stakeholder perspectives represented in the team's chart:

- **Tejas — Business owner:** interested in productivity, affordability, reliable operation and reducing avoidable operating effort.
- **Sathyanathan — Professor / HOD:** concerned with practical learning, technical feasibility, maintainability and the ability to demonstrate engineering principles.
- **Keerthi — Industrial robotics technical lead:** focused on integration, troubleshooting, reliability and resolving technical faults.

The empathy findings indicate that stakeholders value predictable operation, reduced downtime, straightforward commissioning, clear system feedback and maintainable designs. Small-scale operators may also need an affordable solution that does not depend on complicated specialist workflows.

**Chart evidence:** The original Empathise chart is intended to appear in the project gallery. The photo files are not yet stored in this repository; see the media status note below.

### 2.2 Ideate — generating possible solutions

The team brainstormed a range of Delta Robot applications and supporting system concepts. The ideas included:

1. Automated colour sorting using a colour sensor.
2. Smart food packaging and product transfer.
3. Pharmaceutical package sorting.
4. AI-assisted quality inspection and defect separation.
5. PCB component pick-and-place.
6. AI-based fruit sorting and waste segregation.
7. Chocolate packaging and shape-recognition sorting.
8. Smart panel sorting and bottle-cap inspection.
9. Food decoration and IoT-based warehouse sorting.
10. Gesture- or voice-controlled robot operation.

The proposed intelligent sorting concept uses a camera or sensor to identify an object, a computer-vision program to classify it, a controller to coordinate the actuators and a Delta Robot with a suitable gripper to place the object into a destination bin.

**Initial block-diagram concept:**

Camera / webcam → AI or computer-vision classification (Python) → ESP32 / Arduino main controller → servo control → Delta Robot and gripper → destination bins.

The team's chart also identifies a possible three-bin outcome: a first category bin, a second category bin and a reject bin. The exact classification categories and sensing method will be selected during a future application-specific build.

**Chart evidence:** The original Ideation / Innovation Brainstorming and Block Diagram chart is intended to appear in the project gallery.

### 2.3 Define — selecting the problem to address

The Define phase consolidated the stakeholder needs and brainstorming results into a focused design direction.

**Target users:** Small-scale manufacturing operators and teams seeking an accessible pick-and-place demonstrator or an entry-level automation platform.

**User needs:**
- Easy operation.
- Quick tool changes.
- Adaptable gripping for different products.
- Simple troubleshooting and clear status feedback.

**Pain points:**
- Time-consuming changeovers.
- Complex controls.
- Risk of product damage from unsuitable gripping.
- Difficult fault identification.
- Integration effort that can delay adoption.

**Key insight:** Operators need flexible automation that is straightforward to operate, adapt and maintain.

**Point of view:** Small-scale manufacturing operators need an affordable and adaptable Delta Robot because conventional automation can involve complicated operation, time-consuming changeovers and unsuitable gripping arrangements.

**How might we question:** How might we develop an affordable, user-friendly Delta Robot that simplifies pick-and-place operations, enables quick tool changes and adapts gripping to different products?

**Final problem statement:** Develop a modular and user-friendly Delta Robot for small-scale manufacturing that reduces changeover complexity, simplifies operation and troubleshooting, and can handle different products with an appropriately selected gripping tool.

### 2.4 Design response

| Identified need or pain point | Design response / next step |
|---|---|
| Complex controls | Mobile-friendly browser interface for manual movement |
| Difficult troubleshooting | OLED status feedback and visible operating information |
| Time-consuming changeovers | Modular tool interface; quick-change hardware remains future work |
| Unsuitable gripping | Select and calibrate an end-effector for each product; adaptive gripping remains future work |
| Integration effort | ESP32 Wi-Fi access point and standalone browser control interface |

## 3. Final Prototype — construction and demonstration

The final Semester 1 outcome is a working cardboard Delta Robot prototype presented at the class-level Design Thinking Laboratory expo. The structure demonstrates the three-actuator parallel mechanism: each SG90 servo drives an upper arm, paired lower rods connect the arms to a triangular moving platform, and the coordinated mechanism demonstrates the intended pick-and-place motion concept.

The prototype integrates an ESP32-WROOM-32 controller and an SSD1306 OLED display. The firmware project includes wireless control and demonstration modes; actual performance and calibration must be verified on the physical assembly.

### 3.1 Prototype demonstration video

The project team supplied a video of the Delta Robot working. The video is intended to be embedded here as the primary evidence of the final prototype demonstration:

**[Delta Robot working demonstration video](../media/delta-robot-working.mp4)**

> **Media upload pending:** The video source is available in the project conversation, but the connected GitHub file tool currently supports text files only. The MP4 has not yet been committed to this repository, so the link will become playable after the video is uploaded to `media/delta-robot-working.mp4`.

### 3.2 Design-thinking chart photographs

The original handwritten charts should be retained as project evidence rather than replaced with rewritten summaries:

- [Empathise chart photograph](../media/design-thinking/empathise-chart.jpg)
- [Ideate and block-diagram chart photograph](../media/design-thinking/ideate-block-diagram.jpg)
- [Project ideas and required-components chart photograph](../media/design-thinking/project-ideas-components.jpg)

> **Photo upload pending:** These image links define the intended repository paths. The original photographs have not yet been uploaded as binary image files through the available GitHub connection.

### 3.3 Prototype evidence and scope

The cardboard prototype is an educational proof of concept. It demonstrates the mechanical arrangement and intended control approach; it does not establish industrial payload, cycle time, repeatability, positional accuracy or production reliability. Those performance measures require controlled testing and recorded results.

## 3. Project objectives

- Construct a working educational Delta robot prototype.
- Understand the function of the upper arms, paired lower rods and moving platform.
- Integrate three servo actuators with an ESP32 controller.
- Provide basic manual and demonstration control.
- Display basic operating status on an OLED.
- Present the prototype and explain its engineering principles.
- Establish a technically verified path towards a CAD-designed and 3D-printed revision.

## 4. Mechanical design and nominal dimensions

The assembly drawing supplied with the project records the following nominal dimensions. Values marked provisional or assumed must be checked against the physical prototype before they are used for manufacturing.

| Parameter | Drawing value | Status / note |
|---|---:|---|
| Base / upper plate envelope | 245 × 250 mm | Provisional; measure physical plate |
| Frame height | 350 mm | Drawing dimension |
| Plate thickness | 6 mm | Assumed in drawing |
| Vertical supports | 3 supports, 80 mm wide | Drawing assumption |
| Support thickness | 6 mm | Assumed |
| Upper servo arm | 90 mm | Pivot-centre dimension |
| Lower connecting rods | 147 mm | Pivot-centre dimension; two rods per arm |
| Moving platform | Equilateral triangle, 80 mm side | Drawing dimension |
| Servo motors | 3 × SG90 | Component specification |

### 4.1 Main mechanical elements

**Upper arms:** Each servo drives an upper arm. The arm length is specified as 90 mm from pivot centre to pivot centre in the supplied drawing.

**Lower connecting rods:** Each arm assembly connects to the moving platform through a pair of lower rods. The drawing specifies 147 mm pivot-centre length for each rod. The paired-link arrangement helps constrain the moving platform.

**Moving platform:** The moving platform is an equilateral triangular plate with an 80 mm side length. It is the moving member to which a future gripper or suction end effector may be attached.

**Frame and plates:** The prototype drawing shows a rectangular base and upper plate supported by three vertical members. The frame maintains the relative positions of the actuators and working area.

### 4.2 Servo mounting coordinates

The supplied top-plan drawing lists the following coordinates:

| Servo reference | X (mm) | Y (mm) |
|---|---:|---:|
| P1 | 120 | 15 |
| P2 | 225 | 170 |
| P3 | 30 | 195 |

These coordinates are reproduced from the drawing. Their datum, orientation and consistency with the physical assembly must be confirmed before creating the CAD model. Do not assume that the drawing coordinate labels alone define the complete servo horn or linkage geometry.

## 5. Electronics and control architecture

### 5.1 Main components

| Component | Role in the prototype |
|---|---|
| ESP32-WROOM-32 | Main controller; Wi-Fi connectivity and servo command generation |
| 3 × SG90 servo motors | Actuation of the three upper arms |
| SSD1306 OLED, 0.96 in, 128 × 64 | Basic status display over I²C |
| HX-2S-D20 BMS | Protection and management interface for the 2-cell series battery pack, subject to module specifications |
| LM2596 buck converter | DC voltage step-down module; output must be adjusted and verified |
| 2 × 18650 cells | 2S battery pack, 7.4 V nominal |

### 5.2 Power architecture

The drawing indicates a 2S battery arrangement using two 18650 cells, a BMS and an LM2596 buck converter to obtain a lower-voltage supply rail. The exact wiring, cell specification, BMS ratings and converter output current must be verified against the actual modules.

The BMS is not a voltage regulator. The buck converter is not a substitute for a correctly configured battery protection system. Servo current demand can vary significantly with load and movement; therefore, the servo supply must be appropriately rated. The ESP32 and servo supply should share a suitable common ground when required by the signal interface. Do not supply servo motor current from the ESP32 3.3 V output.

### 5.3 Controller and interface

The firmware documentation identifies the following assignments:

| Function | ESP32 pin |
|---|---|
| Servo 1 signal | GPIO 18 |
| Servo 2 signal | GPIO 19 |
| Servo 3 signal | GPIO 23 |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |

Confirm these assignments against the exact firmware revision and physical wiring before operation.

## 6. Firmware and operating concept

The ESP32 firmware developed for the prototype includes the following intended or documented functions:

- Wi-Fi access point operation.
- Browser-based manual servo control.
- A demonstration movement sequence.
- OLED status information.
- ArduinoOTA support.
- Browser-based firmware update capability.

The current direction-mixing approach is a demonstration control method and is not, by itself, a validated inverse-kinematics implementation. A production-quality motion controller would require measured geometry, a defined coordinate system, inverse-kinematics calculations, joint-limit handling, calibration and motion validation.

### 6.1 Servo travel and calibration

The SG90 is a small hobby servo generally specified for a nominal range around 0–180 degrees, with actual usable travel depending on the unit and linkage. A 200-degree command must not be assumed to be achievable. Calibrate each servo and horn arrangement individually, establish safe mechanical limits and avoid forcing the servo against a mechanical stop.

## 7. Proposed pick-and-place application

A future sorting demonstrator may use the following sequence:

1. A camera or sensor detects an object in the working area.
2. A computer-vision program classifies the object.
3. The classification is converted into a destination command.
4. The controller coordinates the three servo actuators.
5. A suitable end effector picks up the object.
6. The robot transfers the object to the selected bin.

Possible destination categories include colour-based bins and a reject bin. The end effector, object detection, classification and conveyor integration are future development items unless separately demonstrated and documented.

## 8. Prototype demonstration

The Semester 1 prototype was presented at a class-level project expo as part of the Design Thinking Laboratory activity. The demonstration provided an opportunity to explain the mechanical arrangement, servo actuation, embedded controller and the intended pick-and-place use case.

The prototype should be described as a working educational model. No unverified claims are made here about industrial throughput, payload capacity, positional accuracy, repeatability or reliability.

## 9. Limitations and engineering verification plan

The following items should be resolved before the next design iteration:

1. Measure the physical base and upper plate, support locations and frame height.
2. Confirm all servo pivot coordinates against a clearly defined CAD datum.
3. Measure servo horn pivot offsets and actual upper-arm pivot-centre lengths.
4. Confirm the lower-rod centre-to-centre length and paired-rod spacing.
5. Measure moving-platform attachment points and end-effector interface.
6. Record servo neutral positions and safe travel limits.
7. Verify the battery, BMS and buck-converter ratings and wiring.
8. Validate the complete motion envelope and check for collisions.
9. Develop and test inverse kinematics against measured geometry.
10. Record repeatability, payload and cycle-time results only after controlled testing.

## 10. Semester 2 development roadmap

The next phase aims to move from a cardboard proof of concept towards a more precise, maintainable and application-oriented robotic system.

### Phase 1 — Measurement and CAD

- Measure the existing prototype and establish a consistent coordinate system.
- Create a parametric CAD assembly for the frame, arms, rods and moving platform.
- Check joint locations, clearances and the complete motion envelope.
- Produce dimensioned engineering drawings.

### Phase 2 — 3D printing and mechanical refinement

- Select suitable materials and print settings for prototype components.
- Manufacture and assemble the revised parts.
- Evaluate joint fit, stiffness, wear and alignment.
- Revise components based on observed mechanical performance.

### Phase 3 — Kinematics and controls

- Derive and implement inverse kinematics for the measured geometry.
- Calibrate servo zero positions and joint limits.
- Develop coordinated trajectories and smooth motion profiles.
- Test workspace, repeatability and load handling using documented procedures.

### Phase 4 — Application development

- Investigate camera-based object detection and classification.
- Develop application-specific grippers or suction tooling.
- Prototype a sorting workflow with clearly defined object categories.
- Evaluate safety, reliability and performance against measurable criteria.

### Phase 5 — Advanced interface exploration

MCP-based integration is a possible future extension. A laptop-hosted MCP server could provide a structured interface for voice-driven commands, while the ESP32 remains responsible for low-level actuator control. Any such interface should use bounded, validated commands and retain local motion and safety limits.

## 11. Conclusion

The Delta Robot project has provided a practical introduction to parallel robotic mechanisms, mechanical linkages, servo actuation, embedded control and design thinking. The cardboard prototype served as a proof of concept and a platform for explaining the intended pick-and-place mechanism at the class-level expo.

The planned Semester 2 work will focus on measurement-led CAD development, 3D-printed mechanical components, validated kinematics and application-specific automation. Progress towards an industry-oriented system will depend on documented engineering verification and measured performance rather than appearance alone.

## 12. Acknowledgement

The team acknowledges the guidance and support of **Satyanadhan Sir, Head of the Department of Robotics and Autonomous Systems**, during the Design Thinking Laboratory project.

The team also acknowledges the contributions of its members in ideation, construction, integration and project demonstration.

---

## Appendix A — Repository resources

- [Project overview](../README.md)
- [Interactive 3D model](../3d-model/index.html)
- [Firmware documentation](../firmware/README.md)
- [Engineering notes](project-notes.md)

## Appendix B — Source and validation status

This report is based on the project details and assembly drawing supplied for the repository. Values described as provisional or assumed require physical verification. The report should be updated when the original presentation, final firmware source, CAD files, photographs, test data and final wiring diagram are added.
