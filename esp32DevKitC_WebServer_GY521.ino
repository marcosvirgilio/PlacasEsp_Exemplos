#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

const char* ssid = "SCNET_1511D";
const char* password = "V@len1511";

WebServer server(80);
Adafruit_MPU6050 mpu;

// Página HTML com atualização automática via JavaScript (Fetch API)
String getHTML() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang="pt-BR">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Leitura GY-521 - ESP32</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; background: #f4f4f9; margin-top: 30px; }
    .card { background: #fff; max-width: 400px; margin: 15px auto; padding: 20px; border-radius: 10px; box-shadow: 0 2px 6px rgba(0,0,0,0.1); }
    h1 { color: #333; }
    h2 { color: #007bff; margin-bottom: 10px; font-size: 18px; }
    p { font-size: 18px; margin: 6px 0; }
    span { font-weight: bold; color: #222; }
  </style>
</head>
<body>
  <h1>Sensor GY-521 (MPU-6050)</h1>
  
  <div class="card">
    <h2>Acelerômetro (m/s²)</h2>
    <p>X: <span id="ax">0.00</span></p>
    <p>Y: <span id="ay">0.00</span></p>
    <p>Z: <span id="az">0.00</span></p>
  </div>

  <div class="card">
    <h2>Giroscópio (rad/s)</h2>
    <p>X: <span id="gx">0.00</span></p>
    <p>Y: <span id="gy">0.00</span></p>
    <p>Z: <span id="gz">0.00</span></p>
  </div>

  <div class="card">
    <h2>Temperatura Interna</h2>
    <p><span id="temp">0.0</span> °C</p>
  </div>

  <script>
    setInterval(() => {
      fetch('/dados')
        .then(res => res.json())
        .then(d => {
          document.getElementById('ax').innerText = d.ax;
          document.getElementById('ay').innerText = d.ay;
          document.getElementById('az').innerText = d.az;
          document.getElementById('gx').innerText = d.gx;
          document.getElementById('gy').innerText = d.gy;
          document.getElementById('gz').innerText = d.gz;
          document.getElementById('temp').innerText = d.temp;
        });
    }, 500);
  </script>
</body>
</html>
)rawliteral";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", getHTML());
}

// Rota que retorna os valores do sensor em formato JSON
void handleDados() {
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  String json = "{";
  json += "\"ax\":\"" + String(a.acceleration.x, 2) + "\",";
  json += "\"ay\":\"" + String(a.acceleration.y, 2) + "\",";
  json += "\"az\":\"" + String(a.acceleration.z, 2) + "\",";
  json += "\"gx\":\"" + String(g.gyro.x, 2) + "\",";
  json += "\"gy\":\"" + String(g.gyro.y, 2) + "\",";
  json += "\"gz\":\"" + String(g.gyro.z, 2) + "\",";
  json += "\"temp\":\"" + String(temp.temperature, 1) + "\"";
  json += "}";

  server.send(200, "application/json", json);
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22); // SDA = 21, SCL = 22

  if (!mpu.begin()) {
    Serial.println("Falha ao encontrar o chip MPU6050! Verifique os fios SDA/SCL.");
    while (1) { delay(10); }
  }
  Serial.println("MPU6050 encontrado!");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nIP: http://" + WiFi.localIP().toString());

  server.on("/", handleRoot);
  server.on("/dados", handleDados);
  server.begin();
}

void loop() {
  server.handleClient();
}