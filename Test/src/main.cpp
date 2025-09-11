#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <LittleFS.h>
#include <ESP8266WebServer.h>

// Configura tu red WiFi
const char* ssid = "TecAlumnos";
const char* password = "Tec#48rrDA1";

// Inicializa servidor web en el puerto 80
ESP8266WebServer server(80);

void setup() {
  Serial.begin(115200);

  // Inicializa LittleFS
  if(!LittleFS.begin()){
    Serial.println("Error al montar LittleFS");
    return;
  }

  // Conexión a WiFi
  WiFi.begin(ssid, password);
  Serial.print("Conectando a WiFi");
  while(WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi conectado!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  // Ruta raíz
  server.on("/", HTTP_GET, [](){
    File file = LittleFS.open("/index.html", "r");
    if(!file){
      server.send(500, "text/plain", "Archivo no encontrado");
      return;
    }
    server.streamFile(file, "text/html");
    file.close();
  });

  server.begin();
  Serial.println("Servidor iniciado");
}

void loop() {
  server.handleClient();
}
