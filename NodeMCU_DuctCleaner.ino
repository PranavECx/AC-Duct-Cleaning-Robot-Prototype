#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ================= WIFI =================
const char* ssid = "DUCT_CLEANER";
const char* password = "cleaner123";

ESP8266WebServer server(80);

// ================= MOTOR DRIVER =================
#define IN1 D0
#define IN2 D1
#define IN3 D2
#define IN4 D3

// ================= BRUSH RELAY =================
#define BRUSH_RELAY D5

// ================= DUST SENSOR =================
#define DUST_LED D6
#define DUST_SENSOR A0

const int DUST_THRESHOLD = 350;

// ================= ULTRASONIC SENSOR =================
#define TRIG_PIN D7
#define ECHO_PIN D4

// ================= BUZZER RELAY =================
#define BUZZER_RELAY D8

// Change to true if your buzzer relay is active LOW.
const bool BUZZER_ACTIVE_LOW = false;

// Distance threshold in cm
const float OBJECT_DISTANCE = 5.0;

// Existing brush relay logic
const bool RELAY_ACTIVE_LOW = false;

// ================= MOVEMENT =================
enum Movement {
  STOPPED,
  FORWARD,
  BACKWARD,
  LEFT,
  RIGHT
};

Movement currentMovement = STOPPED;

// ================= BRUSH MODES =================
enum BrushMode {
  AUTO_MODE,
  MANUAL_ON,
  MANUAL_OFF
};

BrushMode brushMode = AUTO_MODE;

bool brushState = false;
bool objectDetected = false;

// Dust-triggered buzzer runs for 5 seconds without blocking the web server.
bool dustAlertActive = false;
unsigned long dustBuzzerStart = 0;
const unsigned long DUST_BUZZER_DURATION = 5000;

int dustValue = 0;
float distanceCm = -1;

unsigned long lastDustRead = 0;
unsigned long lastUltrasonicRead = 0;

// ================= BRUSH CONTROL =================
void setBrush(bool state) {
  brushState = state;
  digitalWrite(BRUSH_RELAY, state ? HIGH : LOW);
}

// ================= BUZZER CONTROL =================
void setBuzzer(bool state) {
  if (BUZZER_ACTIVE_LOW) {
    digitalWrite(BUZZER_RELAY, state ? LOW : HIGH);
  } else {
    digitalWrite(BUZZER_RELAY, state ? HIGH : LOW);
  }
}

// ================= CAR CONTROL =================
void stopCar() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  currentMovement = STOPPED;
}

// Existing direction logic preserved
void moveForward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  currentMovement = FORWARD;
}

void moveBackward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  currentMovement = BACKWARD;
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  currentMovement = LEFT;
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  currentMovement = RIGHT;
}

// ================= DUST SENSOR =================
void updateDustSensor() {
  if (millis() - lastDustRead < 100) {
    return;
  }

  lastDustRead = millis();

  digitalWrite(DUST_LED, LOW);
  delayMicroseconds(280);

  dustValue = analogRead(DUST_SENSOR);

  delayMicroseconds(40);
  digitalWrite(DUST_LED, HIGH);

  delayMicroseconds(9680);

  // Automatic dust response:
  // If dust reaches 350 or above, turn the brush ON and start the buzzer
  // for 5 seconds. The buzzer timer is non-blocking, so the web dashboard
  // and robot controls continue working.
  if (dustValue >= DUST_THRESHOLD) {
    setBrush(true);
    if (!dustAlertActive) {
      dustAlertActive = true;
      dustBuzzerStart = millis();
      setBuzzer(true);
    }
  } else {
    dustAlertActive = false;
  }

  // Keep the original manual brush controls available when dust is below
  // the threshold; AUTO mode follows the sensor.
  if (brushMode == MANUAL_OFF && dustValue < DUST_THRESHOLD) {
    setBrush(false);
  } else if (brushMode == MANUAL_ON && dustValue < DUST_THRESHOLD) {
    setBrush(true);
  }
}

// ================= ULTRASONIC SENSOR =================
void updateUltrasonic() {
  if (millis() - lastUltrasonicRead < 100) {
    return;
  }

  lastUltrasonicRead = millis();

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 12000);

  if (duration == 0) {
    distanceCm = -1;
    objectDetected = false;
  } else {
    distanceCm = duration * 0.0343 / 2.0;

    objectDetected =
      (distanceCm > 0 && distanceCm <= OBJECT_DISTANCE);
  }

  // The buzzer is ON if an obstacle is detected OR the dust alert timer is active.
  // The dust alert timer is handled in loop().
  setBuzzer(objectDetected || dustAlertActive);
}

// ================= DUST BUZZER TIMER =================
void updateDustBuzzerTimer() {
  if (dustAlertActive && millis() - dustBuzzerStart >= DUST_BUZZER_DURATION) {
    dustAlertActive = false;
    // If no obstacle is currently detected, turn the buzzer OFF.
    setBuzzer(objectDetected);
  }
}

// ================= DASHBOARD =================
String dashboardPage() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta charset="UTF-8">
<title>AC Duct Cleaning Robot</title>

<style>
body {
  font-family: Arial, sans-serif;
  background: #edf2f7;
  text-align: center;
  padding: 15px;
}

.card {
  background: white;
  max-width: 430px;
  margin: 12px auto;
  padding: 18px;
  border-radius: 15px;
  box-shadow: 0 3px 10px #ccc;
}

button {
  padding: 14px 16px;
  margin: 5px;
  border: none;
  border-radius: 8px;
  color: white;
  font-size: 16px;
  min-width: 100px;
  background: #2563eb;
  touch-action: none;
  user-select: none;
}

.stop { background: #dc2626; }
.brush { background: #16a34a; }
.auto { background: #7c3aed; }

.value {
  font-size: 34px;
  font-weight: bold;
}

.alert {
  font-size: 19px;
  font-weight: bold;
  color: #dc2626;
}

.clear {
  font-size: 19px;
  font-weight: bold;
  color: #16a34a;
}
</style>
</head>

<body>

<h2>AC Duct Cleaning Robot</h2>

<div class="card">
<h3>Car Movement</h3>

<div>
<button id="forward">FORWARD</button>
</div>

<div>
<button id="left">LEFT</button>
<button class="stop" id="stop">STOP</button>
<button id="right">RIGHT</button>
</div>

<div>
<button id="backward">BACKWARD</button>
</div>

<p>Hold a movement button to move.</p>
<p>Release it to stop.</p>
</div>

<div class="card">
<h3>Brush Motor</h3>

<p>Brush status: <b id="brushStatus">Loading...</b></p>

<button class="brush" onclick="cmd('brush_on')">BRUSH ON</button>
<button class="stop" onclick="cmd('brush_off')">BRUSH OFF</button>
<button class="auto" onclick="cmd('auto')">AUTO MODE</button>
</div>

<div class="card">
<h3>Dust Sensor</h3>

<div class="value" id="dust">---</div>
<p>Automatic threshold: 350 ADC</p><p>At 350 or above: brush ON, buzzer ON for 5 seconds.</p>
<p id="dustStatus">Reading sensor...</p>
<p id="mode">Mode: AUTO</p>
</div>

<div class="card">
<h3>Ultrasonic Obstacle Detection</h3>

<p>Distance:</p>
<div class="value" id="distance">---</div>

<p id="obstacleStatus">Checking duct...</p>
<p>Buzzer: <b id="buzzerStatus">OFF</b></p>
<p>Alert threshold: 5 cm</p>
</div>

<script>
let activeMove = null;

function sendMove(action) {
  fetch('/move?action=' + action).catch(() => {});
}

function startMove(action) {
  if (activeMove === action) return;

  activeMove = action;
  sendMove(action);
}

function releaseMove() {
  if (activeMove !== null) {
    activeMove = null;
    sendMove('stop');
  }
}

function bindHoldButton(id, action) {
  const button = document.getElementById(id);

  button.addEventListener('pointerdown', function(e) {
    e.preventDefault();
    button.setPointerCapture(e.pointerId);
    startMove(action);
  });

  button.addEventListener('pointerup', function(e) {
    e.preventDefault();
    releaseMove();
  });

  button.addEventListener('pointercancel', releaseMove);
  button.addEventListener('lostpointercapture', releaseMove);
}

bindHoldButton('forward', 'forward');
bindHoldButton('backward', 'backward');
bindHoldButton('left', 'left');
bindHoldButton('right', 'right');

document.getElementById('stop').addEventListener('click', function() {
  releaseMove();
  sendMove('stop');
});

function cmd(action) {
  fetch('/cmd?action=' + action)
    .then(() => refreshStatus())
    .catch(() => {});
}

function refreshStatus() {
  fetch('/status')
    .then(response => response.json())
    .then(data => {
      document.getElementById('dust').innerText = data.dust;

      document.getElementById('brushStatus').innerText =
        data.brush ? 'ON' : 'OFF';

      document.getElementById('dustStatus').innerText =
        data.dust >= 350 ? 'Threshold reached' : 'Below threshold';

      document.getElementById('mode').innerText =
        'Mode: ' + data.mode;

      document.getElementById('distance').innerText =
        data.distance < 0 ? 'No echo' : data.distance.toFixed(1) + ' cm';

      const status = document.getElementById('obstacleStatus');

      if (data.obstacle) {
        status.innerText = 'WARNING: Object detected in the duct!';
        status.className = 'alert';
      } else {
        status.innerText = 'Duct is clear';
        status.className = 'clear';
      }

      document.getElementById('buzzerStatus').innerText =
        data.buzzer ? 'ON' : 'OFF';
    })
    .catch(() => {});
}

setInterval(refreshStatus, 500);
refreshStatus();
</script>

</body>
</html>
)rawliteral";

  return page;
}

// ================= MOVEMENT HANDLER =================
void handleMove() {
  String action = server.arg("action");

  if (action == "forward") {
    moveForward();
  } else if (action == "backward") {
    moveBackward();
  } else if (action == "left") {
    turnLeft();
  } else if (action == "right") {
    turnRight();
  } else {
    stopCar();
  }

  server.send(200, "text/plain", "OK");
}

// ================= BRUSH HANDLER =================
void handleCommand() {
  String action = server.arg("action");

  if (action == "brush_on") {
    brushMode = MANUAL_ON;
    setBrush(true);
  } else if (action == "brush_off") {
    brushMode = MANUAL_OFF;
    setBrush(false);
  } else if (action == "auto") {
    brushMode = AUTO_MODE;
    setBrush(dustValue >= DUST_THRESHOLD);
  }

  server.send(200, "text/plain", "OK");
}

// ================= STATUS HANDLER =================
void handleStatus() {
  String mode;

  if (brushMode == AUTO_MODE) {
    mode = "AUTO";
  } else if (brushMode == MANUAL_ON) {
    mode = "MANUAL ON";
  } else {
    mode = "MANUAL OFF";
  }

  String json = "{";

  json += "\"dust\":" + String(dustValue) + ",";
  json += "\"brush\":" + String(brushState ? "true" : "false") + ",";
  json += "\"mode\":\"" + mode + "\",";
  json += "\"distance\":" + String(distanceCm, 1) + ",";
  json += "\"obstacle\":" + String(objectDetected ? "true" : "false") + ",";
  json += "\"buzzer\":" + String(objectDetected ? "true" : "false");

  json += "}";

  server.send(200, "application/json", json);
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  // Initialize motor outputs
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  // Brush relay
  pinMode(BRUSH_RELAY, OUTPUT);
  digitalWrite(BRUSH_RELAY, LOW);

  // Dust sensor
  pinMode(DUST_LED, OUTPUT);
  digitalWrite(DUST_LED, HIGH);

  // Ultrasonic sensor
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  digitalWrite(TRIG_PIN, LOW);

  // Buzzer relay
  pinMode(BUZZER_RELAY, OUTPUT);
  setBuzzer(false);

  stopCar();
  setBrush(false);

  // Wi-Fi access point
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);

  // Dashboard routes
  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html", dashboardPage());
  });

  server.on("/move", HTTP_GET, handleMove);
  server.on("/cmd", HTTP_GET, handleCommand);
  server.on("/status", HTTP_GET, handleStatus);

  server.begin();

  Serial.println();
  Serial.println("AC Duct Cleaning Robot Started");
  Serial.print("Wi-Fi Name: ");
  Serial.println(ssid);
  Serial.print("Dashboard IP: ");
  Serial.println(WiFi.softAPIP());
}

// ================= MAIN LOOP =================
void loop() {
  server.handleClient();

  updateDustSensor();
  updateUltrasonic();
  updateDustBuzzerTimer();
}

