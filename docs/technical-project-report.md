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

### 1.3 Project introduction poster

The team's introductory chart presents the project as **“Delta Robot — High-Speed Parallel Robot for Pick-and-Place Operations.”** It introduces the structure and working principle of a Delta Robot, its main features, advantages and representative industrial applications.

The poster identifies the main structural elements as a fixed base, three servo-driven arms / parallel linkages and an end effector. It illustrates the pick-and-place cycle as moving from an initial position, approaching an object, picking it, moving to the destination, releasing it and returning. The poster also highlights pharmaceutical handling, electronics assembly, food packaging and sorting operations as application areas.

![Delta Robot introduction and applications poster](../media/design-thinking/delta-robot-introduction-poster.jpg)

*Figure 1. Original project introduction poster prepared by the team. The image file must be uploaded to the repository path shown above.*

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

The team developed three stakeholder personas and empathy maps to understand the needs of people who may specify, operate, integrate or maintain industrial robotic systems.

#### Persona 1 — Tejas, Business Owner

- **Organisation / domain:** Private company; manufacturing and professional services.
- **Says:** Integration between robots and PLCs is challenging; commissioning takes considerable time; troubleshooting must be faster.
- **Thinks:** How can robot programming time be reduced? How can integration become seamless? How can recurring faults be prevented?
- **Does:** Programs and configures industrial robots; integrates robots with PLCs and sensors; conducts testing and commissioning.
- **Feels:** Frustrated by recurring technical issues; pressured by commissioning deadlines; concerned about unexpected downtime.
- **Pain points:** High labour dependency and production bottlenecks.
- **Desired gains:** Increased production speed and reduced operational costs.

#### Persona 2 — Sathyanathan, Professor / HOD

- **Organisation / domain:** Robotics and AI.
- **Says:** The suitable robot solution depends on the application; productivity and speed are important; the solution must be scalable.
- **Thinks:** Is the investment economically viable? Will the solution integrate with existing systems? Can it support future expansion?
- **Does:** Analyses payload, reach and cycle time; monitors robot performance through dashboards; evaluates scalability and commissioning.
- **Feels:** Cautious about implementation risks; confident when a system is reliable and efficient; satisfied by measurable improvements.
- **Pain points:** High operational expenses and integration/connectivity challenges.
- **Desired gains:** Improved accuracy and reliability, and better production visibility.

#### Persona 3 — Keerthi, Technical Lead

- **Organisation / domain:** FANUC; industrial robotics and automation.
- **Says:** Robot downtime affects production; automation systems must be reliable and scalable; troubleshooting must be faster.
- **Thinks:** How can recurring faults be prevented? Can automation performance be monitored centrally? How can engineering processes be standardised?
- **Does:** Conducts testing and commissioning; troubleshoots technical faults; coordinates engineering teams and customer requirements.
- **Feels:** Concerned about unexpected downtime; motivated by solving complex problems; satisfied when systems work reliably.
- **Pain points:** Troubleshooting delays and integration complexity.
- **Desired gains:** Faster troubleshooting and more efficient engineering.

#### Empathy findings

Across the three personas, the recurring themes are integration effort, commissioning time, downtime, maintainability, reliability, productivity and cost. These findings informed the team's focus on accessible controls, visible operating status, adaptable tooling and a design that can be measured and improved.

### 2.2 Ideate — generating possible solutions

The team brainstormed application opportunities for a Delta Robot, with an emphasis on pick-and-place operations:

1. Automated colour sorting using a colour sensor.
2. Smart food packaging and product transfer.
3. Pharmaceutical package sorting.
4. AI-assisted quality inspection and defect separation.
5. PCB component pick-and-place.
6. AI-based fruit sorting and waste segregation.
7. Automatic chocolate packaging.
8. Shape-recognition sorting.
9. Smart panel sorting and bottle-cap inspection.
10. Food decoration.
11. IoT-based warehouse sorting.
12. Gesture- or voice-controlled Delta Robot operation.

The ideation chart also records the following possible system components and their roles:

| Component | Intended role |
|---|---|
| Arduino / ESP32 | Main controller |
| Three servo motors | Arm movement |
| Delta Robot frame | Mechanical structure |
| Connecting rods | Connect and constrain the arms |
| Gripper / suction cup | Pick objects |
| IR sensor | Object detection |
| Colour sensor | Colour identification |
| Conveyor belt | Object transportation |
| Power supply | Electrical power |

#### Proposed intelligent sorting block diagram

Camera / webcam (captures object images) → AI / computer vision in Python (classifies colour, shape or defects) → ESP32 / Arduino main controller (receives classification and issues motion commands) → servo control (coordinates movement) → Delta Robot and gripper (picks and places the object) → destination bins.

The brainstorming chart illustrates three possible destinations: Bin 1, Bin 2 and Bin 3, with example labels Red, Green and Reject. The camera-based AI classification and sensor-based sorting are proposed application concepts, not claims about functions already implemented in the Semester 1 cardboard prototype.

### 2.3 Define — narrowing the problem

The Define phase translated the empathy findings and ideation work into a focused problem for the project. Four problem areas were considered.

#### Problem 1 — Lack of practical learning resources

**Problem statement:** Students and educational institutions need an accessible, functional Delta Robot reference model because theoretical explanations and simulations alone can make it difficult to understand real-world working principles, movement and industrial applications.

**4W analysis:**

| 4W | Definition |
|---|---|
| Who | Engineering students and faculty members |
| What | A practical reference model to understand Delta Robot mechanisms |
| Where | Engineering colleges, robotics laboratories and educational institutions |
| Why | Limited hands-on exposure makes robot kinematics and applications difficult to understand |

#### Problem 2 — Product damage during handling

**Problem statement:** Packaging-line operators need a gentle and precise product-handling system because excessive gripping force and inaccurate placement can damage delicate products and increase material wastage.

**4W analysis:**

| 4W | Definition |
|---|---|
| Who | Line operators and quality-control personnel |
| What | Gentle gripping and accurate product placement |
| Where | Food-processing and pharmaceutical packaging lines |
| Why | Products can be crushed, deformed or incorrectly positioned |

#### Problem 3 — Time-consuming product changeovers

**Problem statement:** Operations managers need a flexible and easily configurable automation system because changing product sizes and packaging formats requires lengthy manual adjustments and causes production downtime.

**4W analysis:**

| 4W | Definition |
|---|---|
| Who | Production and operations managers |
| What | Faster product changeovers |
| Where | Automated manufacturing and packaging facilities |
| Why | Manual tool replacement and conveyor adjustments consume production time |

#### Problem 4 — Complex maintenance and fault diagnosis

**Problem statement:** Maintenance technicians need a user-friendly monitoring and diagnostic system because complex error codes and calibration difficulties increase troubleshooting time and unplanned production stoppages.

**4W analysis:**

| 4W | Definition |
|---|---|
| Who | Maintenance technicians and automation engineers |
| What | Simple fault detection and troubleshooting |
| Where | Industrial Delta Robot installations |
| Why | Technical complexity and calibration errors increase downtime |

### 2.4 Selected problem — Point of View

After considering the four problem areas, the project focuses on the needs of small-scale manufacturing operators.

**Point-of-View statement:**

> Small-scale manufacturing machine operators need an affordable, easy-to-operate and adaptable Delta Robot because frequent product changes, complicated controls, unsuitable gripping force and difficult fault identification can interrupt production and reduce operational efficiency.

### 2.5 How Might We question

> How might we design an affordable and user-friendly Delta Robot for small-scale manufacturing industries that simplifies pick-and-place operations, enables quick end-effector changes, adapts gripping force to different products and provides easy-to-understand diagnostics?

### 2.6 Final problem statement

> Develop a modular and user-friendly Delta Robot for small-scale manufacturing industries that reduces changeover complexity, simplifies operation and troubleshooting, and handles different products with suitable gripping force.

### 2.7 Define-phase design priorities

The Define work identifies the following requirements for the design direction:

1. **Target users:** Small-scale manufacturing industries and machine operators.
2. **User needs:** Easy operation, quick tool changes, adaptable gripping and simple troubleshooting.
3. **Pain points:** Time-consuming changeovers, product damage risk, complex controls and difficult fault identification.
4. **Key insight:** Operators need flexible automation that is easy to configure, operate and maintain.
5. **Design direction:** An affordable, modular and adaptive Delta Robot for pick-and-place applications.

These are requirements and design goals. The current cardboard prototype demonstrates the basic mechanism and control concept; quick-change tooling, force-adaptive gripping and diagnostic functions remain development objectives rather than verified completed features.

### 2.8 Design response

| Identified need or pain point | Prototype response / future development |
|---|---|
| Complex controls | ESP32 Wi-Fi access point and browser-based manual control |
| Difficult troubleshooting | OLED status feedback; more detailed diagnostics are future work |
| Time-consuming changeovers | Modular end-effector interface planned for a later revision |
| Unsuitable gripping | Application-specific gripper design and gripping-force control planned |
| Integration effort | ESP32-based control architecture; broader PLC / industrial integration remains future work |

## 3. Final Prototype — construction and demonstration

The final Semester 1 outcome is a working cardboard Delta Robot prototype presented at the class-level Design Thinking Laboratory expo. The structure demonstrates the three-actuator parallel mechanism: each SG90 servo drives an upper arm, paired lower rods connect the arms to a triangular moving platform, and the coordinated mechanism demonstrates the intended pick-and-place motion concept.

The prototype integrates an ESP32-WROOM-32 controller and an SSD1306 OLED display. The firmware project includes wireless control and demonstration modes; actual performance and calibration must be verified on the physical assembly.

### 3.1 Prototype demonstration video

The project team supplied a video of the Delta Robot working. The video is intended to be embedded here as the primary evidence of the final prototype demonstration:

**[Delta Robot working demonstration video](../media/delta-robot-working.mp4)**

> **Media upload pending:** The video source is available in the project conversation, but the connected GitHub file tool currently supports text files only. The MP4 has not yet been committed to this repository, so the link will become playable after the video is uploaded to `media/delta-robot-working.mp4`.

### 3.2 Design-thinking chart photographs

The original handwritten charts should be retained as project evidence rather than replaced with rewritten summaries:

- ![Empathise persona and empathy-map chart](../media/design-thinking/empathise-personas-chart.jpg)
- ![Delta Robot introduction poster](../media/design-thinking/delta-robot-introduction-poster.jpg)
- [Ideate and block-diagram chart photograph](../media/design-thinking/ideate-block-diagram.jpg)
- [Project ideas and required-components chart photograph](../media/design-thinking/project-ideas-components.jpg)
- [Define phase — Point of View, How Might We and final problem statement](../media/design-thinking/define-pov-hmw-final-problem.png)
- [Define phase — four problem statements and 4W analysis](../media/design-thinking/define-four-problem-statements.png)
- [Define phase — target users and user needs](../media/design-thinking/define-target-users-needs.png)

> **Photo upload pending:** These image links define the intended repository paths. The original photographs have not yet been uploaded as binary image files through the available GitHub connection.

### 3.3 Prototype evidence and scope

The cardboard prototype is an educational proof of concept. It demonstrates the mechanical arrangement and intended control approach; it does not establish industrial payload, cycle time, repeatability, positional accuracy or production reliability. Those performance measures require controlled testing and recorded results.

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
