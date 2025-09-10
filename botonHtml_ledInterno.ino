#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// 📶 Configura tu WiFi
const char* ssid = "TecAlumnos";
const char* password = "Tec#48rrDA1";

// Servidor en puerto 80
ESP8266WebServer server(80);

// Estado del LED
bool ledState = false;

// 🔹 Página HTML embebida
String paginaHTML = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Control de LED</title>
</head>
<body>
    <h1>Control de LED</h1>
    <p>Estado del LED: %STATE%</p>
    <form action="/toggle" method="get">
        <button id="ledButton" class="%CLASS%">%BUTTON%</button>
    </form>
</body>
</html>
)rawliteral";

void handleRoot() {
  String html = paginaHTML;
  html.replace("%STATE%", ledState ? "ENCENDIDO" : "APAGADO");
  html.replace("%BUTTON%", ledState ? "Apagar LED" : "Encender LED");
  html.replace("%CLASS%", ledState ? "off" : "on");
  server.send(200, "text/html", html);
}

void handleToggle() {
  ledState = !ledState;
  digitalWrite(LED_BUILTIN, ledState ? LOW : HIGH); // LOW = encendido en ESP8266
  handleRoot();
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_BUILTIN, OUTPUT);
  digitalWrite(LED_BUILTIN, HIGH); // LED apagado al inicio

  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConectado a WiFi");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/toggle", handleToggle);

  server.begin();
  Serial.println("Servidor iniciado");
}

void loop() {
  server.handleClient();
}

