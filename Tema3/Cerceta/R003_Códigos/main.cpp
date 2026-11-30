#include <OneWire.h>
#include <DallasTemperature.h>
#include "Arduino.h"
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "S25 FE de Andy";
const char* password = "12345678";

String serverName = "http://10.184.238.44:8080/guardarTemperatura";

#ifndef LED_BUILTIN
  #define LED_BUILTIN 17
#endif

#define PINDATOS 4

float tempC;

OneWire oneWire(PINDATOS);
DallasTemperature sensors(&oneWire);

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  sensors.begin();

  delay(500);
  Serial.print("\nConectando a la red: ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConexión WiFi establecida");
  Serial.print("Dirección IP asignada: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // 1. Verificar conexión WiFi
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Se perdió la conexión WiFi. Reconectando...");
    WiFi.disconnect();
    WiFi.reconnect();
    delay(5000);
    return;
  }

  sensors.requestTemperatures();
  delay(1000);
  tempC = sensors.getTempCByIndex(0);

  if (tempC != DEVICE_DISCONNECTED_C) {
    digitalWrite(LED_BUILTIN, HIGH);
    Serial.print("Temperatura: ");
    Serial.println(tempC);

    HTTPClient http;
    http.begin(serverName);
    http.addHeader("Content-Type", "application/json");

    String jsonPayload = "{\"temperatura\":" + String(tempC) + "}";

    int httpResponseCode = http.POST(jsonPayload);

    if (httpResponseCode > 0) {
      Serial.print("Respuesta del servidor: ");
      Serial.println(httpResponseCode);
      Serial.println(http.getString());
    } else {
      Serial.print("Error en el envío HTTP: ");
      Serial.println(httpResponseCode);
    }

    http.end();
    digitalWrite(LED_BUILTIN, LOW);
  } else {
    Serial.println("Error: Sensor DS18B20 desconectado");
  }
  
  delay(5000);
}
