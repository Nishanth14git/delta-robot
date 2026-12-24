# Project documentation

## Design thinking

### Empathize
Stakeholders include production operators, quality staff, engineering students and faculty, packaging teams, and robotics-lab users. Their needs include faster sorting, consistent handling, reduced manual repetition and easier understanding of parallel-robot motion.

### Define
Manual sorting takes time; defective products may reach customers; different object sizes need different handling; quality inspection needs speed and consistency; and product changeovers can increase manufacturing effort.

### Ideate
Ideas explored include AI fruit sorting, smart medicine sorting, waste segregation, chocolate packaging, shape-recognition sorting, smart panel sorting, bottle-cap inspection, food decoration, IoT warehouse sorting and gesture-controlled robot operation.

### Proposed concept
Use a camera or sensor to identify an object, classify its colour/shape or condition on a computer, send the classification to the controller, and use the Delta robot to pick and place the object into the correct destination.

## Block diagram

Camera / webcam → AI or computer-vision classification (Python) → ESP32 / Arduino main controller → servo control → Delta robot and gripper → Bin 1 / Bin 2 / reject bin.

## Mechanical construction

The mechanism has three upper servo arms and three paired lower connecting rods. The lower rods connect the driven arms to a triangular moving platform. The parallel linkage constrains the platform orientation while the three actuators coordinate its position. Actual motion accuracy depends on measured pivot geometry and calibration.

## Electronics

- ESP32-WROOM-32: main controller and Wi-Fi interface.
- Three SG90 servos: actuator movement.
- HX-2S-D20 BMS: protection for a 2S lithium-ion battery pack; it does not replace a regulated power supply.
- LM2596 buck converter: steps the battery voltage down to a regulated lower voltage such as 5 V, subject to module rating and adjustment.
- SSD1306 0.96-inch OLED: displays ready state, mode, direction and servo angles.
- 2 × 18650 cells in series: 2S battery pack, 7.4 V nominal.

## Future development

1. Measure and rebuild the mechanical frame in CAD.
2. Validate geometry and inverse kinematics against measured pivot positions.
3. Replace provisional cardboard/handmade parts with dimensionally controlled printed or machined components.
4. Integrate a camera and computer-vision classification.
5. Develop application-specific grippers and sorting bins.
6. Add MCP-based voice interaction as a future interface, with laptop-hosted MCP server and ESP32 command bridge.

## Presentation note

Keep the interactive 3D simulation as its own HTML page and link to it from the presentation. A screenshot may be used as a preview, but it is not a replacement for the interactive model.
