/*
  Smart Waste Bin & Auto Fill-Level Monitoring
  Board: ESP32 DevKit
  Dashboard: Wi-Fi Access Point + Web Server
  Libraries: ESP32Servo (install from Arduino Library Manager)

  IMPORTANT WIRING:
  HC-SR04 sensors use 5V. Their ECHO pins are 5V logic.
  Each ECHO must go through the 1kΩ (top) + 2kΩ (bottom-to-GND)
  voltage divider before connecting to an ESP32 GPIO.
  Never connect an HC-SR04 ECHO pin directly to the ESP32.

  Wi-Fi:
  SSID: SmartWasteBin
  Password: WasteBin123
  Dashboard: http://192.168.4.1
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include "secrets.h"

/// ---------------- PIN CONFIGURATION ----------------
const int TRIG_HAND = 5;
const int ECHO_HAND = 4;       // through 1kΩ / 2kΩ divider

const int TRIG_FILL = 19;
const int ECHO_FILL = 18;      // through 1kΩ / 2kΩ divider

const int SERVO_PIN = 23;

const int LED_GREEN_1 = 27;
const int LED_GREEN_2 = 25;
const int LED_RED_1 = 26;
const int LED_RED_2 = 33;      // resolves diagram's GPIO23 conflict

/// ---------------- PROJECT SETTINGS ----------------
const float BIN_HEIGHT_CM = 35.0;          // CHANGE to your bin's measured inside height
const float HAND_OPEN_DISTANCE_CM = 20.0;  // lid opens when a hand is nearer than this
const float FULL_THRESHOLD_PERCENT = 80.0; // red status begins at this fill percentage

const int SERVO_CLOSED_ANGLE = 0;
const int SERVO_OPEN_ANGLE = 90;
const unsigned long LID_OPEN_TIME_MS = 3000;
const unsigned long SENSOR_INTERVAL_MS = 250;
const unsigned long SERIAL_INTERVAL_MS = 2000;

const char* AP_SSID = WIFI_AP_SSID;
const char* AP_PASSWORD = WIFI_AP_PASSWORD;

WebServer server(80);
Servo lidServo;

float handDistanceCm = -1.0;
float fillDistanceCm = -1.0;
float fillPercent = 0.0;
bool sensor1Valid = false;
bool sensor2Valid = false;
bool lidIsOpen = false;
bool handTriggerArmed = true; // require the hand to move away before another automatic opening
unsigned long lidOpenedAt = 0;
unsigned long lastSensorRead = 0;
unsigned long lastSerialPrint = 0;

const char DASHBOARD_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<meta name="theme-color" content="#102a43">
<title>Smart Waste Bin</title>
<style>
:root{color-scheme:dark;--bg:#0b1726;--panel:#14263b;--muted:#a9bacb;--text:#f4f8fc;--green:#32d583;--red:#ff6677;--blue:#63b3ed}
*{box-sizing:border-box}body{margin:0;background:linear-gradient(145deg,#0b1726,#102a43);font-family:Arial,sans-serif;color:var(--text);min-height:100vh}
main{width:min(920px,94%);margin:28px auto}.head{display:flex;justify-content:space-between;align-items:center;gap:12px;flex-wrap:wrap}
h1{font-size:clamp(24px,4vw,36px);margin:0}.sub{color:var(--muted);margin:8px 0 22px}
.pill{border:1px solid #31516d;border-radius:99px;padding:8px 12px;color:var(--green);font-size:13px}
.grid{display:grid;grid-template-columns:repeat(auto-fit,minmax(230px,1fr));gap:16px}
.card{background:rgba(20,38,59,.95);border:1px solid #29445f;border-radius:18px;padding:20px;box-shadow:0 12px 30px #0003}
.label{font-size:13px;color:var(--muted);text-transform:uppercase;letter-spacing:.08em}
.value{font-size:34px;font-weight:700;margin:12px 0 6px}.small{color:var(--muted);font-size:13px}
.track{height:14px;background:#263d55;border-radius:20px;overflow:hidden;margin:16px 0 8px}
.bar{height:100%;width:0;background:var(--green);border-radius:20px;transition:width .35s}
.status{font-weight:700;margin-top:8px}.green{color:var(--green)}.red{color:var(--red)}
.actions{display:flex;gap:10px;flex-wrap:wrap;margin-top:16px}
button{border:0;border-radius:10px;padding:12px 16px;font-weight:700;background:#2475b9;color:white;cursor:pointer}
button.secondary{background:#344c65}button:disabled{opacity:.5;cursor:not-allowed}
footer{color:var(--muted);font-size:12px;text-align:center;margin:22px 0}
.note{font-size:12px;color:var(--muted);line-height:1.5;margin-top:14px}
</style>
</head>
<body><main>
<div class="head"><h1>♻️ Smart Waste Bin</h1><span class="pill" id="connection">Connecting…</span></div>
<p class="sub">Live fill-level monitoring and automatic lid control</p>
<section class="grid">
 <article class="card">
  <div class="label">Waste fill level</div><div class="value" id="percent">--%</div>
  <div class="track"><div class="bar" id="bar"></div></div>
  <div class="status" id="fillStatus">Waiting for sensor…</div>
  <p class="small">Estimated distance from sensor to waste: <b id="fillDistance">--</b></p>
 </article>
 <article class="card">
  <div class="label">Automatic lid</div><div class="value" id="lid">CLOSED</div>
  <div class="small">Hand sensor distance: <b id="handDistance">--</b></div>
  <div class="actions"><button id="openBtn" onclick="sendLid('open')">Open lid</button><button class="secondary" onclick="sendLid('close')">Close lid</button></div>
  <p class="note">Manual controls are provided for testing. The lid also opens automatically when a hand is detected.</p>
 </article>
 <article class="card">
  <div class="label">System status</div><div class="value" id="system">Starting</div>
  <div class="small">Green LEDs: <b id="greenState">--</b></div>
  <div class="small">Red LEDs: <b id="redState">--</b></div>
  <p class="note">Dashboard updates automatically every second while connected to the ESP32 Wi-Fi network.</p>
 </article>
</section>
<footer>Smart Waste Bin • ESP32 local Wi-Fi dashboard • No cloud account required</footer>
</main>
<script>
async function refresh(){
 try{
  const r=await fetch('/api/status',{cache:'no-store'}); if(!r.ok)throw Error('HTTP '+r.status);
  const d=await r.json();
  document.getElementById('connection').textContent='● ESP32 connected';
  document.getElementById('percent').textContent=d.fillValid?d.fillPercent.toFixed(1)+'%':'--';
  document.getElementById('bar').style.width=(d.fillValid?d.fillPercent:0)+'%';
  document.getElementById('bar').style.background=d.isFull?'var(--red)':'var(--green)';
  document.getElementById('fillStatus').textContent=d.fillValid?(d.isFull?'BIN ALMOST FULL':'BIN NOT FULL'):'Fill sensor unavailable';
  document.getElementById('fillStatus').className='status '+(d.fillValid?(d.isFull?'red':'green'):'');
  document.getElementById('fillDistance').textContent=d.fillValid?d.fillDistanceCm.toFixed(1)+' cm':'No reading';
  document.getElementById('handDistance').textContent=d.handValid?d.handDistanceCm.toFixed(1)+' cm':'No reading';
  document.getElementById('lid').textContent=d.lidOpen?'OPEN':'CLOSED';
  document.getElementById('lid').className='value '+(d.lidOpen?'green':'');
  document.getElementById('system').textContent=d.fillValid&&d.handValid?'ONLINE':'CHECK SENSORS';
  document.getElementById('greenState').textContent=d.greenLeds?'ON':'OFF';
  document.getElementById('redState').textContent=d.redLeds?'ON':'OFF';
 }catch(e){document.getElementById('connection').textContent='● Reconnecting…';}
}
async function sendLid(action){
 try{await fetch('/api/lid?action='+action,{method:'POST'});refresh();}
 catch(e){alert('Could not contact ESP32. Check Wi-Fi connection.');}
}
refresh();setInterval(refresh,1000);
</script>
</body></html>
)HTML";

float readDistanceCm(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // 30 ms timeout is approximately 5 m; invalid readings return -1.
  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) return -1.0;
  float distance = duration * 0.0343f / 2.0f;
  if (distance < 2.0f || distance > 400.0f) return -1.0;
  return distance;
}

void setLid(bool open) {
  lidIsOpen = open;
  lidServo.write(open ? SERVO_OPEN_ANGLE : SERVO_CLOSED_ANGLE);
  if (open) lidOpenedAt = millis();
}

void updateLeds() {
  // A failed fill sensor must not be shown as a healthy/green bin.
  if (!sensor2Valid) {
    digitalWrite(LED_GREEN_1, LOW);
    digitalWrite(LED_GREEN_2, LOW);
    digitalWrite(LED_RED_1, LOW);
    digitalWrite(LED_RED_2, LOW);
    return;
  }

  bool full = fillPercent >= FULL_THRESHOLD_PERCENT;
  digitalWrite(LED_GREEN_1, full ? LOW : HIGH);
  digitalWrite(LED_GREEN_2, full ? LOW : HIGH);
  digitalWrite(LED_RED_1, full ? HIGH : LOW);
  digitalWrite(LED_RED_2, full ? HIGH : LOW);
}

void readSensors() {
  // Read sensors sequentially to reduce ultrasonic cross-talk.
  handDistanceCm = readDistanceCm(TRIG_HAND, ECHO_HAND);
  sensor1Valid = handDistanceCm > 0;
  delay(35);
  fillDistanceCm = readDistanceCm(TRIG_FILL, ECHO_FILL);
  sensor2Valid = fillDistanceCm > 0;

  if (sensor2Valid) {
    float raw = (BIN_HEIGHT_CM - fillDistanceCm) / BIN_HEIGHT_CM * 100.0f;
    fillPercent = constrain(raw, 0.0f, 100.0f);
  }
  updateLeds();
}

void handleRoot() {
  server.send_P(200, "text/html", DASHBOARD_HTML);
}

void handleStatus() {
  bool full = sensor2Valid && fillPercent >= FULL_THRESHOLD_PERCENT;
  String json = "{";
  json += "\"handValid\":" + String(sensor1Valid ? "true" : "false") + ",";
  json += "\"handDistanceCm\":" + String(handDistanceCm, 1) + ",";
  json += "\"fillValid\":" + String(sensor2Valid ? "true" : "false") + ",";
  json += "\"fillDistanceCm\":" + String(fillDistanceCm, 1) + ",";
  json += "\"fillPercent\":" + String(fillPercent, 1) + ",";
  json += "\"isFull\":" + String(full ? "true" : "false") + ",";
  json += "\"lidOpen\":" + String(lidIsOpen ? "true" : "false") + ",";
  json += "\"greenLeds\":" + String(sensor2Valid && !full ? "true" : "false") + ",";
  json += "\"redLeds\":" + String(sensor2Valid && full ? "true" : "false");
  json += "}";
  server.send(200, "application/json", json);
}

void handleLid() {
  if (!server.hasArg("action")) {
    server.send(400, "text/plain", "Missing action");
    return;
  }
  String action = server.arg("action");
  if (action == "open") {
    setLid(true);
    server.send(200, "text/plain", "Lid opened");
  } else if (action == "close") {
    setLid(false);
    server.send(200, "text/plain", "Lid closed");
  } else {
    server.send(400, "text/plain", "Action must be open or close");
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_HAND, OUTPUT);
  pinMode(ECHO_HAND, INPUT);
  pinMode(TRIG_FILL, OUTPUT);
  pinMode(ECHO_FILL, INPUT);

  pinMode(LED_GREEN_1, OUTPUT);
  pinMode(LED_GREEN_2, OUTPUT);
  pinMode(LED_RED_1, OUTPUT);
  pinMode(LED_RED_2, OUTPUT);

  digitalWrite(TRIG_HAND, LOW);
  digitalWrite(TRIG_FILL, LOW);

  lidServo.setPeriodHertz(50);
  lidServo.attach(SERVO_PIN, 500, 2400);
  setLid(false);

  WiFi.mode(WIFI_AP);
  bool apStarted = WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.println();
  Serial.println("=== Smart Waste Bin ===");
  Serial.println(apStarted ? "Wi-Fi AP started" : "Wi-Fi AP failed");
  Serial.print("SSID: "); Serial.println(AP_SSID);
  Serial.print("Dashboard: http://"); Serial.println(WiFi.softAPIP());

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/lid", HTTP_POST, handleLid);
  server.begin();
}

void loop() {
  server.handleClient();

  unsigned long now = millis();
  if (now - lastSensorRead >= SENSOR_INTERVAL_MS) {
    lastSensorRead = now;
    readSensors();

    // Open once per hand approach. Rearm only after the hand moves clearly away.
    if (sensor1Valid && handDistanceCm > HAND_OPEN_DISTANCE_CM + 5.0f) {
      handTriggerArmed = true;
    }
    if (sensor1Valid && handDistanceCm <= HAND_OPEN_DISTANCE_CM &&
        handTriggerArmed && !lidIsOpen) {
      setLid(true);
      handTriggerArmed = false;
    }
  }

  if (lidIsOpen && now - lidOpenedAt >= LID_OPEN_TIME_MS) {
    setLid(false);
  }

  if (now - lastSerialPrint >= SERIAL_INTERVAL_MS) {
    lastSerialPrint = now;
    Serial.print("Fill: ");
    if (sensor2Valid) { Serial.print(fillPercent, 1); Serial.print("%"); }
    else Serial.print("invalid");
    Serial.print(" | Hand: ");
    if (sensor1Valid) { Serial.print(handDistanceCm, 1); Serial.print(" cm"); }
    else Serial.print("invalid");
    Serial.print(" | Lid: ");
    Serial.println(lidIsOpen ? "OPEN" : "CLOSED");
  }
}
