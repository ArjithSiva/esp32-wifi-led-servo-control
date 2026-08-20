/*
  08 - ESP32 Wi-Fi LED + Servo Web Control
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const int LED_PIN = 2;
const int SERVO_PIN = 4;

WebServer server(80);
Servo myServo;
bool ledState = false;

const char PAGE[] PROGMEM = R"rawliteral(
<!DOCTYPE html><html><head><title>ESP32 Control</title>
<meta name="viewport" content="width=device-width, initial-scale=1">
<style>
body{font-family:sans-serif;text-align:center;margin-top:40px}
button{font-size:20px;padding:12px 24px;margin:8px;border-radius:8px;border:none;background:#2563eb;color:white}
input[type=range]{width:80%}
</style></head><body>
<h2>ESP32 LED + Servo Control</h2>
<button onclick="fetch('/led/on')">LED ON</button>
<button onclick="fetch('/led/off')">LED OFF</button>
<p>Servo angle: <span id="val">90</span>&deg;</p>
<input type="range" min="0" max="180" value="90" oninput="document.getElementById('val').innerText=this.value; fetch('/servo/'+this.value)">
</body></html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", PAGE);
}

void handleLedOn() {
  ledState = true;
  digitalWrite(LED_PIN, HIGH);
  server.send(200, "text/plain", "LED ON");
}

void handleLedOff() {
  ledState = false;
  digitalWrite(LED_PIN, LOW);
  server.send(200, "text/plain", "LED OFF");
}

void handleServo() {
  if (server.hasArg("angle")) return; // unused, path-based instead
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  myServo.attach(SERVO_PIN);
  myServo.write(90);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/led/on", handleLedOn);
  server.on("/led/off", handleLedOff);

  // /servo/<angle> e.g. /servo/45
  server.onNotFound([]() {
    String path = server.uri();
    if (path.startsWith("/servo/")) {
      int angle = path.substring(7).toInt();
      angle = constrain(angle, 0, 180);
      myServo.write(angle);
      server.send(200, "text/plain", "Servo set to " + String(angle));
    } else {
      server.send(404, "text/plain", "Not found");
    }
  });

  server.begin();
}

void loop() {
  server.handleClient();
}
