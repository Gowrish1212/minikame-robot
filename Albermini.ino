#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include "minikame.h"

// Wi-Fi Access Point Credentials
const char* ssid = "MiniKame-AP";
const char* password = "password123";

WebServer server(80);
MiniKame robot;

// HTML & JavaScript Remote Control UI
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>MiniKame Controller</title>
  <style>
    body { font-family: sans-serif; text-align: center; background: #1a1a1a; color: white; padding-top: 20px; }
    .btn { background: #007bff; border: none; color: white; padding: 15px 32px; font-size: 18px; margin: 8px; border-radius: 8px; width: 140px; }
    .btn:active { background: #0056b3; }
    .stop-btn { background: #dc3545; }
  </style>
</head>
<body>
  <h2>MiniKame Robot Controller</h2>
  <div><button class="btn" onclick="sendCmd('/forward')">Forward</button></div>
  <div>
    <button class="btn" onclick="sendCmd('/left')">Left</button>
    <button class="btn stop-btn" onclick="sendCmd('/home')">Stand</button>
    <button class="btn" onclick="sendCmd('/right')">Right</button>
  </div>
  <div><button class="btn" onclick="sendCmd('/dance')">Dance</button></div>

  <script>
    function sendCmd(path) {
      fetch(path).catch(err => console.error(err));
    }
  </script>
</body>
</html>
)rawliteral";

void handleRoot() {
  server.send(200, "text/html", index_html);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // Initialize robot hardware
  robot.init();
  robot.home();

  // Start Wi-Fi SoftAP
  WiFi.softAP(ssid, password);
  Serial.print("Access Point Started! IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Register HTTP routes
  server.on("/", handleRoot);
  server.on("/forward", []() { robot.walk(2, 1200); server.send(200, "text/plain", "OK"); });
  server.on("/left",    []() { robot.turnL(2, 1200); server.send(200, "text/plain", "OK"); });
  server.on("/right",   []() { robot.turnR(2, 1200); server.send(200, "text/plain", "OK"); });
  server.on("/home",    []() { robot.home(); server.send(200, "text/plain", "OK"); });
  server.on("/dance",   []() { robot.dance(2, 1200); server.send(200, "text/plain", "OK"); });

  server.begin();
  Serial.println("HTTP server started.");
}

void loop() {
  server.handleClient();
}