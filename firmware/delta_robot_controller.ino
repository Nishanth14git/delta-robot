/*
  DELTA ROBOT - ESP32 single-sketch demo controller

  Features:
    - ESP32 Wi-Fi access point and built-in mobile webpage
    - Manual jog: LEFT, RIGHT, UP, DOWN, Z UP, Z DOWN
    - Automatic direction demo sequence
    - SSD1306 I2C OLED status display
    - ArduinoOTA wireless updates and browser-based Web OTA
    - Three SG90 servo outputs

  IMPORTANT ENGINEERING LIMITATION:
    This is a small-angle demonstration controller with provisional servo
    mixing, NOT validated Delta-robot inverse kinematics. Exact platform
    translation requires measured base/platform pivot coordinates, servo-axis
    orientations, rod-pair pivot spacing and per-servo calibration. Test with
    the lower linkage disconnected first. Do not attach the mechanism until
    each servo's neutral and direction have been checked.

  Libraries to install in Arduino IDE:
    1. ESP32Servo
    2. Adafruit GFX Library
    3. Adafruit SSD1306
    ArduinoOTA and Update are included with the ESP32 board package.

  Wiring:
    Servo signal wires: P1 GPIO18, P2 GPIO19, P3 GPIO23
    OLED: SDA GPIO21, SCL GPIO22, GND GND, VCC to 3.3V if supported by module
    All servo red wires: separate regulated 5V supply
    All servo brown/black wires: supply GND
    ESP32 GND must connect to servo supply GND
    Never power the servos from the ESP32 3.3V pin.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoOTA.h>
#include <Update.h>
#include <ESP32Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <math.h>

// ---------------- Wi-Fi ----------------
const char* AP_SSID = "Delta Robot";
// Keep real credentials in the local, untracked secrets.h file.
#include "secrets.h"
#ifndef WIFI_AP_PASSWORD
#error "Create secrets.h using secrets.example.h and define WIFI_AP_PASSWORD."
#endif
#ifndef DELTA_OTA_PASSWORD
#error "Create secrets.h using secrets.example.h and define DELTA_OTA_PASSWORD."
#endif
const char* AP_PASSWORD = WIFI_AP_PASSWORD;
WebServer server(80);

// ---------------- Pins ----------------
const uint8_t SERVO_PINS[3] = {18, 19, 23};
const uint8_t OLED_SDA_PIN = 21;
const uint8_t OLED_SCL_PIN = 22;
const uint8_t OLED_ADDRESS = 0x3C;

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
bool oledReady = false;

Servo servo1, servo2, servo3;
Servo* servos[3] = {&servo1, &servo2, &servo3};

// ---------------- Servo calibration ----------------
// Updated user calibration:
//   Vertical DOWN = 90 degrees
//   Middle / HOME = 140 degrees (125 mm measured platform gap)
//   Requested Vertical UP = 200 degrees.
// IMPORTANT: SG90 cannot reach 200 degrees. Commands are limited to 180.
// Test the 90..180 range with linkage disconnected before attaching rods.
const int SERVO_NEUTRAL[3] = {140, 140, 140};
const int SERVO_MIN_ANGLE = 90;
const int SERVO_MAX_ANGLE = 180;
// Reverse an individual servo direction during low-angle calibration by
// changing its sign from +1 to -1. Default values are provisional.
const int SERVO_POLARITY[3] = {+1, +1, +1};
const int MANUAL_STEP_DEG = 1;
// Horizontal demo amplitude around the 140-degree middle position.
// Vertical endpoints are handled separately below.
const int AUTO_AMPLITUDE_DEG = 10;
const unsigned long MANUAL_STEP_INTERVAL_MS = 120;
const unsigned long SERVO_UPDATE_INTERVAL_MS = 20;
const unsigned long AUTO_HOLD_MS = 3500;       // Hold each direction for 3.5 seconds
const unsigned long AUTO_PAUSE_MS = 1000;      // Pause at centre between directions

// ---------------- Provisional direction mixing ----------------
// Servo order: P1, P2, P3. User's convention: P2 side = LEFT, P3 = RIGHT.
// These combinations are only a starting demonstration pattern; verify them
// with the linkage detached. They do NOT guarantee true XYZ platform movement.
struct MoveVector { const char* name; int p1; int p2; int p3; };
enum MoveId { MOVE_STOP, MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN, MOVE_ZUP, MOVE_ZDOWN };
const MoveVector MOVE_VECTORS[] = {
  {"STOP",          0,  0,  0},
  {"LEFT",          0, +1, -1},
  {"RIGHT",         0, -1, +1},
  {"UP",            -1, +1, +1},
  {"DOWN",          +1, -1, -1},
  {"VERTICAL UP",   +1, +1, +1},
  {"VERTICAL DOWN", -1, -1, -1}
};
const MoveId AUTO_SEQUENCE[] = {MOVE_LEFT, MOVE_RIGHT, MOVE_UP, MOVE_DOWN, MOVE_ZUP, MOVE_ZDOWN};
const uint8_t AUTO_SEQUENCE_LENGTH = sizeof(AUTO_SEQUENCE) / sizeof(AUTO_SEQUENCE[0]);

// ---------------- Runtime state ----------------
int targetAngles[3] = {90, 90, 90};
float currentAngles[3] = {90.0f, 90.0f, 90.0f};
MoveId activeMove = MOVE_STOP;
bool autoRunning = false;
bool autoReturningToHome = false;
uint8_t autoIndex = 0;
unsigned long autoHoldStarted = 0;
unsigned long lastManualStep = 0;
unsigned long lastServoUpdate = 0;
unsigned long lastOledUpdate = 0;
String currentMode = "MANUAL";
String displayDirection = "READY";

int clampAngle(int angle) {
  if (angle < SERVO_MIN_ANGLE) return SERVO_MIN_ANGLE;
  if (angle > SERVO_MAX_ANGLE) return SERVO_MAX_ANGLE;
  return angle;
}

const MoveVector& vectorFor(MoveId id) { return MOVE_VECTORS[(int)id]; }
const char* nameForMove(MoveId id) { return vectorFor(id).name; }

void setNeutralTarget() {
  for (int i = 0; i < 3; i++) targetAngles[i] = SERVO_NEUTRAL[i];
}

void applyVectorTarget(MoveId id, int amplitude) {
  // Vertical endpoints use the requested references:
  // DOWN = 90 degrees; UP request = 200 degrees.
  // SG90 physical/software limit is 180 degrees, so UP is capped at 180.
  if (id == MOVE_ZUP) {
    for (int i = 0; i < 3; i++) targetAngles[i] = clampAngle(200);
    return;
  }
  if (id == MOVE_ZDOWN) {
    for (int i = 0; i < 3; i++) targetAngles[i] = clampAngle(90);
    return;
  }

  // Horizontal directions retain the original differential mixing,
  // now centred on the updated 140-degree home position.
  const MoveVector& v = vectorFor(id);
  targetAngles[0] = clampAngle(SERVO_NEUTRAL[0] + v.p1 * SERVO_POLARITY[0] * amplitude);
  targetAngles[1] = clampAngle(SERVO_NEUTRAL[1] + v.p2 * SERVO_POLARITY[1] * amplitude);
  targetAngles[2] = clampAngle(SERVO_NEUTRAL[2] + v.p3 * SERVO_POLARITY[2] * amplitude);
}

bool servosAtTarget() {
  for (int i = 0; i < 3; i++) {
    if (fabs(currentAngles[i] - (float)targetAngles[i]) > 0.6f) return false;
  }
  return true;
}

void updateServoMotion() {
  unsigned long now = millis();
  if (now - lastServoUpdate < SERVO_UPDATE_INTERVAL_MS) return;
  lastServoUpdate = now;
  for (int i = 0; i < 3; i++) {
    float difference = (float)targetAngles[i] - currentAngles[i];
    if (fabs(difference) > 0.6f) {
      currentAngles[i] += (difference > 0.0f) ? 1.0f : -1.0f;
      servos[i]->write((int)round(currentAngles[i]));
    }
  }
}

void updateManualJog() {
  if (activeMove == MOVE_STOP || autoRunning) return;
  unsigned long now = millis();
  if (now - lastManualStep < MANUAL_STEP_INTERVAL_MS) return;
  lastManualStep = now;
  const MoveVector& v = vectorFor(activeMove);
  targetAngles[0] = clampAngle(targetAngles[0] + v.p1 * SERVO_POLARITY[0] * MANUAL_STEP_DEG);
  targetAngles[1] = clampAngle(targetAngles[1] + v.p2 * SERVO_POLARITY[1] * MANUAL_STEP_DEG);
  targetAngles[2] = clampAngle(targetAngles[2] + v.p3 * SERVO_POLARITY[2] * MANUAL_STEP_DEG);
}

void startAutoStep() {
  if (autoIndex >= AUTO_SEQUENCE_LENGTH) {
    autoRunning = false;
    currentMode = "MANUAL";
    displayDirection = "AUTO DONE";
    activeMove = MOVE_STOP;
    setNeutralTarget();
    return;
  }
  autoReturningToHome = false;
  MoveId step = AUTO_SEQUENCE[autoIndex];
  displayDirection = String(nameForMove(step));
  applyVectorTarget(step, AUTO_AMPLITUDE_DEG);
}

void startAutomaticSequence() {
  activeMove = MOVE_STOP;
  autoRunning = true;
  currentMode = "AUTOMATIC";
  autoIndex = 0;
  autoHoldStarted = 0;
  startAutoStep();
}

void updateAutomaticSequence() {
  if (!autoRunning) return;

  if (!autoReturningToHome) {
    // The robot has reached the selected direction. Hold it for 3.5 seconds.
    if (servosAtTarget()) {
      if (autoHoldStarted == 0) {
        autoHoldStarted = millis();
      } else if (millis() - autoHoldStarted >= AUTO_HOLD_MS) {
        setNeutralTarget();
        autoReturningToHome = true;
        autoHoldStarted = 0;
      }
    }
  } else if (servosAtTarget()) {
    // At centre: wait 1 second before starting the next direction.
    if (autoHoldStarted == 0) {
      autoHoldStarted = millis();
    } else if (millis() - autoHoldStarted >= AUTO_PAUSE_MS) {
      autoIndex++;
      autoHoldStarted = 0;
      startAutoStep();
    }
  }
}

MoveId parseMove(String value) {
  value.toUpperCase();
  if (value == "LEFT") return MOVE_LEFT;
  if (value == "RIGHT") return MOVE_RIGHT;
  if (value == "UP") return MOVE_UP;
  if (value == "DOWN") return MOVE_DOWN;
  if (value == "ZUP" || value == "VERTICALUP") return MOVE_ZUP;
  if (value == "ZDOWN" || value == "VERTICALDOWN") return MOVE_ZDOWN;
  return MOVE_STOP;
}

// ---------------- OLED ----------------
void updateOLED(bool force = false) {
  if (!oledReady) return;
  unsigned long now = millis();
  if (!force && now - lastOledUpdate < 150) return;
  lastOledUpdate = now;
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("DELTA ROBOT");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setCursor(0, 15);
  display.print("MODE: "); display.println(currentMode);
  display.setCursor(0, 28);
  display.print("MOVE: "); display.println(displayDirection);
  display.setCursor(0, 43);
  display.print("P1:"); display.print((int)round(currentAngles[0]));
  display.print(" P2:"); display.print((int)round(currentAngles[1]));
  display.setCursor(0, 55);
  display.print("P3:"); display.print((int)round(currentAngles[2]));
  display.display();
}

// ---------------- Mobile webpage ----------------
const char INDEX_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html lang="en"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width, initial-scale=1, maximum-scale=1">
<title>Delta Robot Controller</title>
<style>
*{box-sizing:border-box}body{margin:0;padding:16px;background:#101827;color:#f4f7fb;font-family:Arial,sans-serif;text-align:center}
.wrap{max-width:440px;margin:auto}h1{font-size:24px;margin:8px 0 4px}.sub{color:#aebbd0;font-size:13px;margin-bottom:16px}
.panel{background:#1b293d;border:1px solid #34445d;border-radius:16px;padding:14px;margin:12px 0}
.mode{display:flex;gap:8px}button{border:0;border-radius:12px;padding:15px 10px;font-size:16px;font-weight:bold;color:white;background:#315b91;touch-action:none;user-select:none;-webkit-user-select:none}
button:active{filter:brightness(1.25);transform:scale(.98)}.mode button{flex:1;background:#3d526e}.active{background:#16865e!important}
.grid{display:grid;grid-template-columns:repeat(3,1fr);gap:9px;max-width:330px;margin:10px auto}.move{min-height:66px;background:#2866a6}.blank{visibility:hidden}
.vertical{display:flex;gap:10px}.vertical button{flex:1;background:#7351a6}.stop{background:#b53535;width:100%;margin-top:10px}.center{background:#536477;width:100%;margin-top:8px}
#status{font-size:16px;font-weight:bold;color:#7ee7bb;overflow-wrap:anywhere}.small{color:#aebbd0;font-size:12px;line-height:1.5}
</style></head><body><div class="wrap">
<h1>DELTA ROBOT</h1><div class="sub">ESP32 wireless controller</div>
<div class="panel"><div class="mode"><button id="manualBtn" onclick="setManual()">MANUAL</button><button id="autoBtn" onclick="startAuto()">AUTOMATIC</button></div></div>
<div class="panel"><div>Current status</div><p id="status">Connecting...</p><div class="small">P2 side = LEFT; P3 side = RIGHT</div></div>
<div class="panel"><h3>Horizontal movement</h3><div class="grid">
<div class="blank"></div><button class="move" data-dir="UP">▲<br>UP</button><div class="blank"></div>
<button class="move" data-dir="LEFT">◀<br>LEFT</button><button class="move" style="background:#536477" onclick="stopMove()">STOP</button><button class="move" data-dir="RIGHT">▶<br>RIGHT</button>
<div class="blank"></div><button class="move" data-dir="DOWN">▼<br>DOWN</button><div class="blank"></div></div></div>
<div class="panel"><h3>Vertical movement</h3><div class="vertical"><button class="move" data-dir="ZUP">Z +<br>VERTICAL UP</button><button class="move" data-dir="ZDOWN">Z -<br>VERTICAL DOWN</button></div></div>
<button class="stop" onclick="stopMove()">STOP MOVEMENT</button><button class="center" onclick="centerRobot()">RETURN TO CENTRE</button>
<div class="panel"><a href="/update" style="color:#8fc8ff;font-weight:bold">FIRMWARE UPDATE (WEB OTA)</a></div>
<div class="panel small">Press and hold a direction to jog; release to stop adding movement. STOP holds the current servo target. Use the physical power switch for power-off.</div>
</div><script>
let selectedMode="MANUAL";
async function request(path){try{const r=await fetch(path,{cache:"no-store"});return await r.text()}catch(e){document.getElementById("status").textContent="ESP32 not connected";return ""}}
async function setManual(){selectedMode="MANUAL";await request("/mode?value=manual");refreshStatus()}
async function startAuto(){selectedMode="AUTOMATIC";await request("/auto");refreshStatus()}
async function stopMove(){await request("/stop");refreshStatus()}
async function centerRobot(){await request("/center");refreshStatus()}
function startJog(dir){if(selectedMode!=="MANUAL")return;request("/jog?dir="+encodeURIComponent(dir))}
function releaseJog(){request("/release")}
document.querySelectorAll(".move[data-dir]").forEach(btn=>{
 btn.addEventListener("pointerdown",e=>{e.preventDefault();btn.setPointerCapture(e.pointerId);startJog(btn.dataset.dir)});
 btn.addEventListener("pointerup",e=>{e.preventDefault();releaseJog()});
 btn.addEventListener("pointercancel",releaseJog);btn.addEventListener("lostpointercapture",releaseJog);
 btn.addEventListener("contextmenu",e=>e.preventDefault());
});
async function refreshStatus(){try{const r=await fetch("/status",{cache:"no-store"});const s=await r.json();
 document.getElementById("status").textContent=s.mode+" | "+s.direction+" | P1 "+s.p1+" P2 "+s.p2+" P3 "+s.p3;
 selectedMode=s.mode;document.getElementById("manualBtn").classList.toggle("active",s.mode==="MANUAL");document.getElementById("autoBtn").classList.toggle("active",s.mode==="AUTOMATIC");
 }catch(e){document.getElementById("status").textContent="ESP32 not connected"}}
setInterval(refreshStatus,500);refreshStatus();
</script></body></html>
)rawliteral";

// ---------------- HTTP handlers ----------------
void handleRoot() { server.send_P(200, "text/html", INDEX_HTML); }

void handleJog() {
  if (autoRunning) { server.send(409, "text/plain", "Automatic sequence is running"); return; }
  MoveId requested = parseMove(server.arg("dir"));
  if (requested == MOVE_STOP) { server.send(400, "text/plain", "Unknown direction"); return; }
  currentMode = "MANUAL";
  activeMove = requested;
  displayDirection = String(nameForMove(requested));
  lastManualStep = millis() - MANUAL_STEP_INTERVAL_MS;
  server.send(200, "text/plain", "Jogging " + String(nameForMove(requested)));
}

void handleRelease() {
  activeMove = MOVE_STOP;
  server.send(200, "text/plain", "Released; holding position");
}

void handleStop() {
  activeMove = MOVE_STOP;
  autoRunning = false;
  currentMode = "MANUAL";
  displayDirection = "STOP";
  for (int i = 0; i < 3; i++) targetAngles[i] = clampAngle((int)round(currentAngles[i]));
  server.send(200, "text/plain", "Stopped; holding position");
}

void handleCenter() {
  activeMove = MOVE_STOP;
  autoRunning = false;
  currentMode = "MANUAL";
  displayDirection = "CENTRE";
  setNeutralTarget();
  server.send(200, "text/plain", "Returning to centre");
}

void handleMode() {
  String value = server.arg("value"); value.toLowerCase();
  if (value == "manual") {
    autoRunning = false; activeMove = MOVE_STOP;
    currentMode = "MANUAL"; displayDirection = "READY";
    server.send(200, "text/plain", "Manual mode");
  } else server.send(400, "text/plain", "Use manual mode or /auto");
}

void handleAuto() { startAutomaticSequence(); server.send(200, "text/plain", "Automatic sequence started"); }

void handleStatus() {
  String json = "{";
  json += "\"mode\":\"" + currentMode + "\",";
  json += "\"direction\":\"" + displayDirection + "\",";
  json += "\"p1\":" + String((int)round(currentAngles[0])) + ",";
  json += "\"p2\":" + String((int)round(currentAngles[1])) + ",";
  json += "\"p3\":" + String((int)round(currentAngles[2]));
  json += "}";
  server.send(200, "application/json", json);
}


// ---------------- OTA UPDATE ----------------
// Web OTA page: http://192.168.4.1/update
// Arduino IDE OTA hostname: DeltaRobot-ESP32
// ArduinoOTA password is loaded from local secrets.h.
void handleUpdatePage() {
  const char page[] PROGMEM = R"rawliteral(
  <!doctype html><html><head><meta name="viewport" content="width=device-width,initial-scale=1">
  <title>Delta Robot Firmware Update</title>
  <style>body{font-family:Arial;background:#101827;color:#fff;padding:20px}
  .box{max-width:420px;margin:auto;background:#1b293d;padding:20px;border-radius:14px}
  input,button{font-size:16px;margin:12px 0;width:100%;padding:12px}
  button{background:#16865e;color:white;border:0;border-radius:8px}</style></head>
  <body><div class="box"><h2>Delta Robot OTA</h2>
  <p>Select an ESP32 firmware .bin file generated by Arduino IDE.</p>
  <form method="POST" action="/update" enctype="multipart/form-data">
  <input type="file" name="firmware" accept=".bin" required>
  <button type="submit">Upload firmware</button></form>
  <p>Keep the ESP32 powered and connected until the update finishes.</p>
  <a href="/" style="color:#8fc8ff">Back to robot controls</a></div></body></html>
  )rawliteral";
  server.send(200, "text/html", page);
}

void handleFirmwareUpload() {
  HTTPUpload& upload = server.upload();
  if (upload.status == UPLOAD_FILE_START) {
    Serial.printf("Web OTA receiving: %s\n", upload.filename.c_str());
    if (!Update.begin(UPDATE_SIZE_UNKNOWN)) Update.printError(Serial);
  } else if (upload.status == UPLOAD_FILE_WRITE) {
    if (Update.write(upload.buf, upload.currentSize) != upload.currentSize)
      Update.printError(Serial);
  } else if (upload.status == UPLOAD_FILE_END) {
    if (Update.end(true)) Serial.printf("Web OTA success: %u bytes\n", upload.totalSize);
    else Update.printError(Serial);
  } else if (upload.status == UPLOAD_FILE_ABORTED) {
    Update.abort();
    Serial.println("Web OTA upload aborted");
  }
}

void handleFirmwareUploadResult() {
  bool ok = !Update.hasError();
  server.send(200, "text/plain", ok
    ? "Firmware uploaded. ESP32 will restart."
    : "Firmware update failed. Check the .bin file and try again.");
  if (ok) {
    delay(800);
    ESP.restart();
  }
}

void setupArduinoOTA() {
  ArduinoOTA.setHostname("DeltaRobot-ESP32");
  ArduinoOTA.setPassword(DELTA_OTA_PASSWORD);
  ArduinoOTA.onStart([]() {
    activeMove = MOVE_STOP;
    autoRunning = false;
    Serial.println("ArduinoOTA update started");
  });
  ArduinoOTA.onEnd([]() { Serial.println("ArduinoOTA update finished"); });
  ArduinoOTA.onError([](ota_error_t error) {
    Serial.printf("ArduinoOTA error: %u\n", error);
  });
  ArduinoOTA.begin();
  Serial.println("ArduinoOTA ready: DeltaRobot-ESP32");
}

void setupWebServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/jog", HTTP_GET, handleJog);
  server.on("/release", HTTP_GET, handleRelease);
  server.on("/stop", HTTP_GET, handleStop);
  server.on("/center", HTTP_GET, handleCenter);
  server.on("/mode", HTTP_GET, handleMode);
  server.on("/auto", HTTP_GET, handleAuto);
  server.on("/status", HTTP_GET, handleStatus);
  server.on("/update", HTTP_GET, handleUpdatePage);
  server.on("/update", HTTP_POST, handleFirmwareUploadResult, handleFirmwareUpload);
  server.onNotFound([]() { server.send(404, "text/plain", "Not found"); });
  server.begin();
}

// ---------------- Setup ----------------
void setup() {
  Serial.begin(115200);
  delay(200);

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  oledReady = display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS);
  if (!oledReady) Serial.println("OLED not found: check wiring and address 0x3C/0x3D.");

  // Start servos at the software neutral. Test first with arms disconnected.
  for (int i = 0; i < 3; i++) {
    servos[i]->setPeriodHertz(50);
    servos[i]->attach(SERVO_PINS[i], 1000, 2000);
    currentAngles[i] = SERVO_NEUTRAL[i];
    targetAngles[i] = SERVO_NEUTRAL[i];
    servos[i]->write(SERVO_NEUTRAL[i]);
  }

  WiFi.mode(WIFI_AP);
  bool apOK = WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.println();
  Serial.println("Delta Robot controller");
  Serial.println("Calibration: DOWN=90 deg, MID=140 deg (measured gap 125 mm), requested UP=200 deg.");
  Serial.println("WARNING: SG90 UP command is capped at 180 deg; 200 deg is not physically supported.");
  Serial.println("Horizontal directions remain provisional differential servo mixing, not geometric inverse kinematics.");
  Serial.print("Wi-Fi AP: "); Serial.println(apOK ? "Started" : "FAILED");
  Serial.print("Network: "); Serial.println(AP_SSID);
  Serial.print("Open: http://"); Serial.println(WiFi.softAPIP());

  setupWebServer();
  setupArduinoOTA();
  displayDirection = "READY";
  updateOLED(true);
}

// ---------------- Main loop ----------------
void loop() {
  server.handleClient();
  ArduinoOTA.handle();
  updateManualJog();
  updateAutomaticSequence();
  updateServoMotion();
  updateOLED();
}
