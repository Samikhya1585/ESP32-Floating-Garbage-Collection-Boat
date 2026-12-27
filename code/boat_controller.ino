#include <WiFi.h>
#include <WebServer.h>

// ================ WIFI SETTINGS ================

const char* ssid = "WATER_CLEANING_BOT";
const char* password = "12345678";

WebServer server(80);

// ================ L298N MOTOR PINS ================

#define IN1 27
#define IN2 26
#define IN3 25
#define IN4 33

// ================ ULTRASONIC PINS ================

#define TRIG_PIN 19
#define ECHO_PIN 18

#define OBSTACLE_DISTANCE 40

// ================ LOW ACTIVE RELAY ================

#define RELAY_PIN 14

bool cleaning = true;

// ================ ROBOT VARIABLES ================

String currentDirection = "STOP";

float distanceCM = -1;

bool obstacleDetected = false;

unsigned long lastCommandTime = 0;

const unsigned long COMMAND_TIMEOUT = 700;

// ================ MOTOR FUNCTIONS ================

void stopRobot() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  currentDirection = "STOP";
}

void moveForward() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  currentDirection = "FORWARD";
}

void moveBackward() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  currentDirection = "BACKWARD";
}

void turnLeft() {

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  currentDirection = "LEFT";
}

void turnRight() {

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  currentDirection = "RIGHT";
}

// ================ ULTRASONIC FUNCTION ================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

// ================ OBSTACLE DETECTION ================

void checkObstacle() {

  distanceCM = readDistance();

  obstacleDetected =
    (distanceCM > 0 &&
     distanceCM <= OBSTACLE_DISTANCE);

  // Stop only forward movement

  if (currentDirection == "FORWARD" &&
      obstacleDetected) {

    stopRobot();

    Serial.println("OBSTACLE DETECTED!");
  }
}

// ================ WEBPAGE ================

String webpage() {

  String page = R"rawliteral(

<!DOCTYPE html>
<html>

<head>

<meta name="viewport" content="width=device-width, initial-scale=1">

<title>Water Cleaning Robot</title>

<style>

body {
  margin:0;
  font-family:Arial;
  background:#edf3f1;
  text-align:center;
  color:#20352d;
}

.header {
  background:#087c59;
  color:white;
  padding:22px;
}

.container {
  max-width:450px;
  margin:20px auto;
  padding:15px;
}

.card {
  background:white;
  padding:20px;
  margin:15px 0;
  border-radius:18px;
  box-shadow:0 3px 12px #0002;
}

.grid {
  display:grid;
  grid-template-columns:1fr 1fr 1fr;
  gap:12px;
}

button {
  border:none;
  border-radius:15px;
  padding:18px 5px;
  width:100%;
  font-size:16px;
  font-weight:bold;
  color:white;
  background:#168b68;
  cursor:pointer;
  touch-action:none;
  user-select:none;
}

button:active {
  background:#07583f;
}

.stop {
  background:#e53935;
}

.clean {
  background:#e89b19;
  width:100%;
}

.off {
  background:#555;
}

.distance {
  font-size:35px;
  color:#087c59;
  font-weight:bold;
}

.status {
  font-size:19px;
  font-weight:bold;
  margin:12px;
}

.safe {
  color:green;
}

.danger {
  color:red;
}

</style>

</head>

<body>

<div class="header">

<h2>WATER CLEANING ROBOT</h2>
<p>ESP32 Wireless Control System</p>

</div>

<div class="container">

<div class="card">

<h3>Robot Movement</h3>

<div class="grid">

<div></div>

<button
onpointerdown="move('forward')"
onpointerup="release()"
onpointerleave="release()"
onpointercancel="release()">

▲<br>FORWARD

</button>

<div></div>

<button
onpointerdown="move('left')"
onpointerup="release()"
onpointerleave="release()"
onpointercancel="release()">

◀️<br>LEFT

</button>

<button class="stop" onclick="stopRobot()">

STOP

</button>

<button
onpointerdown="move('right')"
onpointerup="release()"
onpointerleave="release()"
onpointercancel="release()">

▶️<br>RIGHT

</button>

<div></div>

<button
onpointerdown="move('backward')"
onpointerup="release()"
onpointerleave="release()"
onpointercancel="release()">

▼<br>BACKWARD

</button>

<div></div>

</div>

</div>

<div class="card">

<h3>Front Obstacle Detection</h3>

<div class="distance" id="distance">-- cm</div>

<div class="status" id="obstacle">Checking...</div>

</div>

<div class="card">

<h3>Cleaning Belt Control</h3>

<div class="status" id="cleanStatus">CLEANING ON</div>

<button class="clean" id="cleanBtn" onclick="toggleCleaning()">

STOP CLEANING

</button>

</div>

<div class="card">

<h3>Robot Status</h3>

<div class="status" id="robotStatus">STOPPED</div>

</div>

</div>

<script>

let cleaning = true;

let movementTimer = null;

function move(direction) {

  clearInterval(movementTimer);

  fetch('/move?dir=' + direction);

  movementTimer = setInterval(() => {

    fetch('/move?dir=' + direction);

  }, 300);

}

function release() {

  clearInterval(movementTimer);

  movementTimer = null;

  fetch('/move?dir=stop');

}

function stopRobot() {

  release();

}

function toggleCleaning() {

  cleaning = !cleaning;

  fetch('/clean?state=' + (cleaning ? 1 : 0));

  updateCleaning();

}

function updateCleaning() {

  document.getElementById('cleanStatus').innerHTML =
    cleaning ? 'CLEANING ON' : 'CLEANING OFF';

  document.getElementById('cleanBtn').innerHTML =
    cleaning ? 'STOP CLEANING' : 'START CLEANING';

  document.getElementById('cleanBtn').className =
    cleaning ? 'clean' : 'clean off';

}

async function updateStatus() {

  try {

    let response = await fetch('/status');

    let data = await response.json();

    document.getElementById('distance').innerHTML =
      data.distance > 0
      ? data.distance.toFixed(1) + ' cm'
      : 'NO ECHO';

    let obstacle = document.getElementById('obstacle');

    if(data.obstacle) {

      obstacle.innerHTML = 'OBSTACLE DETECTED!';

      obstacle.className = 'status danger';

    } else {

      obstacle.innerHTML = 'PATH CLEAR';

      obstacle.className = 'status safe';

    }

    document.getElementById('robotStatus').innerHTML =
      data.direction;

    if(data.cleaning != cleaning) {

      cleaning = data.cleaning;

      updateCleaning();

    }

  }

  catch(error) {}

}

setInterval(updateStatus, 500);

updateStatus();

</script>

</body>
</html>

)rawliteral";

  return page;
}

// ================ ROOT HANDLER ================

void handleRoot() {

  server.send(200, "text/html", webpage());

}

// ================ MOVEMENT CONTROL ================

void handleMove() {

  if (!server.hasArg("dir")) {

    server.send(400, "text/plain", "Missing direction");

    return;
  }

  String dir = server.arg("dir");

  lastCommandTime = millis();

  if (dir == "forward") {

    checkObstacle();

    if (obstacleDetected) {

      stopRobot();

      server.send(200, "text/plain", "Obstacle detected");

      return;
    }

    moveForward();

  }

  else if (dir == "backward") {

    moveBackward();

  }

  else if (dir == "left") {

    turnLeft();

  }

  else if (dir == "right") {

    turnRight();

  }

  else {

    stopRobot();

  }

  server.send(200, "text/plain", "OK");

}

// ================ CLEANING CONTROL ================

void handleCleaning() {

  if (server.hasArg("state")) {

    cleaning = (server.arg("state") == "1");

    // LOW ACTIVE RELAY

    digitalWrite(RELAY_PIN, cleaning ? LOW : HIGH);

  }

  server.send(200, "text/plain", "OK");

}

// ================ STATUS API ================

void handleStatus() {

  String json = "{";

  json += "\"distance\":";
  json += String(distanceCM, 1);

  json += ",\"obstacle\":";
  json += obstacleDetected ? "true" : "false";

  json += ",\"direction\":\"";
  json += currentDirection;
  json += "\"";

  json += ",\"cleaning\":";
  json += cleaning ? "true" : "false";

  json += "}";

  server.send(200, "application/json", json);

}

// ================ SETUP ================

void setup() {

  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(RELAY_PIN, OUTPUT);

  // LOW ACTIVE RELAY INITIALLY ON

  digitalWrite(RELAY_PIN, LOW);

  cleaning = true;

  stopRobot();

  // START WIFI HOTSPOT

  WiFi.mode(WIFI_AP);

  WiFi.softAP(ssid, password);

  Serial.println();
  Serial.println("WIFI STARTED");

  Serial.print("SSID: ");
  Serial.println(ssid);

  Serial.print("IP ADDRESS: ");
  Serial.println(WiFi.softAPIP());

  // WEB SERVER

  server.on("/", handleRoot);

  server.on("/move", handleMove);

  server.on("/clean", handleCleaning);

  server.on("/status", handleStatus);

  server.begin();

  Serial.println("WEB SERVER STARTED");

}

// ================ MAIN LOOP ================

void loop() {

  server.handleClient();

  checkObstacle();

  // SAFETY TIMEOUT

  if (currentDirection != "STOP" &&
      millis() - lastCommandTime > COMMAND_TIMEOUT) {

    stopRobot();

  }

  delay(20);

}