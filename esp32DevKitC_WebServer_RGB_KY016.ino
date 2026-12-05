#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "SCNET_1511D";
const char* password = "V@len1511";


const int PIN_R = 25;
const int PIN_G = 26;
const int PIN_B = 27;

WebServer server(80);

bool estadoR = false;
bool estadoG = false;
bool estadoB = false;

void aplicarEstados() {
  digitalWrite(PIN_R, estadoR ? HIGH : LOW);
  digitalWrite(PIN_G, estadoG ? HIGH : LOW);
  digitalWrite(PIN_B, estadoB ? HIGH : LOW);
}

String textoStatus() {
  return "R: " + String(estadoR ? "ON" : "OFF") +
         " | G: " + String(estadoG ? "ON" : "OFF") +
         " | B: " + String(estadoB ? "ON" : "OFF");
}

String buildHtml() {
  String html = "<!DOCTYPE html><html lang='pt-BR'><head>";
  html += "<meta charset='UTF-8'>";
  html += "<meta name='viewport' content='width=device-width, initial-scale=1.0'>";
  html += "<title>ESP32 KY-016 Combinado</title>";
  html += "<style>";
  html += "body { font-family: Arial, sans-serif; text-align: center; margin-top: 40px; background: #14171f; color: #f4f6fb; }";
  html += ".box { background: #1f2430; display: inline-block; padding: 26px; border-radius: 12px; }";
  html += ".btn { padding: 14px 22px; font-size: 16px; margin: 6px; border: none; border-radius: 8px; color: #fff; cursor: pointer; font-weight: bold; opacity: 0.65; transition: 0.15s; }";
  html += ".btn.ativo { opacity: 1; outline: 3px solid #ffffff; }";
  html += ".r { background: #d92638; }";
  html += ".g { background: #1f9d55; }";
  html += ".b { background: #2563eb; }";
  html += ".off { background: #4b5563; opacity: 1; }";
  html += "</style></head><body><div class='box'>";
  html += "<h2>Botões Combinados - KY-016</h2>";
  html += "<div>";
  html += "<button id='btnR' class='btn r" + String(estadoR ? " ativo" : "") + "' onclick=\"alternar('r')\">Vermelho</button>";
  html += "<button id='btnG' class='btn g" + String(estadoG ? " ativo" : "") + "' onclick=\"alternar('g')\">Verde</button>";
  html += "<button id='btnB' class='btn b" + String(estadoB ? " ativo" : "") + "' onclick=\"alternar('b')\">Azul</button>";
  html += "</div>";
  html += "<div style='margin-top: 12px;'>";
  html += "<button class='btn off' onclick=\"apagarTudo()\">Apagar Tudo</button>";
  html += "</div>";
  html += "<p id='status' style='margin-top: 18px;'>" + textoStatus() + "</p>";
  html += "<script>";
  html += "function atualizarBotoes(txt) {";
  html += "  document.getElementById('status').innerText = txt;";
  html += "  const rOn = txt.includes('R: ON');";
  html += "  const gOn = txt.includes('G: ON');";
  html += "  const bOn = txt.includes('B: ON');";
  html += "  document.getElementById('btnR').classList.toggle('ativo', rOn);";
  html += "  document.getElementById('btnG').classList.toggle('ativo', gOn);";
  html += "  document.getElementById('btnB').classList.toggle('ativo', bOn);";
  html += "}";
  html += "function alternar(cor) {";
  html += "  fetch('/toggle/' + cor, { cache: 'no-store' })";
  html += "    .then(res => res.text())";
  html += "    .then(txt => atualizarBotoes(txt));";
  html += "}";
  html += "function apagarTudo() {";
  html += "  fetch('/all-off', { cache: 'no-store' })";
  html += "    .then(res => res.text())";
  html += "    .then(txt => atualizarBotoes(txt));";
  html += "}";
  html += "</script>";
  html += "</div></body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", buildHtml());
}

void handleToggleR() {
  estadoR = !estadoR;
  aplicarEstados();
  Serial.println(textoStatus());
  server.send(200, "text/plain", textoStatus());
}

void handleToggleG() {
  estadoG = !estadoG;
  aplicarEstados();
  Serial.println(textoStatus());
  server.send(200, "text/plain", textoStatus());
}

void handleToggleB() {
  estadoB = !estadoB;
  aplicarEstados();
  Serial.println(textoStatus());
  server.send(200, "text/plain", textoStatus());
}

void handleAllOff() {
  estadoR = false;
  estadoG = false;
  estadoB = false;
  aplicarEstados();
  Serial.println(textoStatus());
  server.send(200, "text/plain", textoStatus());
}

void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(PIN_R, OUTPUT);
  pinMode(PIN_G, OUTPUT);
  pinMode(PIN_B, OUTPUT);
  aplicarEstados();

  WiFi.begin(ssid, password);
  Serial.print("Conectando ao Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConectado! IP: http://" + WiFi.localIP().toString());

  server.on("/", handleRoot);
  server.on("/toggle/r", handleToggleR);
  server.on("/toggle/g", handleToggleG);
  server.on("/toggle/b", handleToggleB);
  server.on("/all-off", handleAllOff);
  server.begin();
}

void loop() {
  server.handleClient();
}