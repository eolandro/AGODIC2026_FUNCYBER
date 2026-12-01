#include <OneWire.h>
#include <DallasTemperature.h>
#include "Arduino.h"
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "samsungs8";
const char* password = "papasxd25";
String serverName = "http://192.168.43.27:8080/guardarTemperatura";

#ifndef LED_BUILTIN
  #define LED_BUILTIN 2
#endif

#define PINDATOS 25

OneWire oneWire(PINDATOS);

DallasTemperature sensors(&oneWire);

float tempC;

void setup()
{
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);

  // Inicializar el sensor de temperatura
  sensors.begin();


  //wifi
  delay(500);
  Serial.println();
  Serial.print("Conectado a la red: ");
  Serial.println(ssid);

  //iniciar la conexión wifi
  WiFi.begin(ssid, password);

  //esperar hasta que la conexión wifi esté establecida
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println(".");
    digitalWrite(LED_BUILTIN, HIGH);
  }

  digitalWrite(LED_BUILTIN, LOW);

  //confirmación de conexión exitosa
  Serial.println("\n Conexión wifi establecida");
  Serial.print("Dirección IP asignada: ");
  Serial.println(WiFi.localIP());

  Serial.print("Gateway: ");
  Serial.println(WiFi.gatewayIP());

  Serial.print("Mascara de subred: ");
  Serial.println(WiFi.subnetMask());
}

void loop()
{
  // se solicita a los sensores la medicion de la temperatura
  sensors.requestTemperatures();

  // Tiempo para que los sensores respondan
  delay(1000);

  // Calcular la temperatura
  tempC = sensors.getTempCByIndex(0);

  if (tempC != DEVICE_DISCONNECTED_C) {
    Serial.println(tempC);
  }

  Serial.println("---");

  // POST
  WiFiClient client;
  HTTPClient http;

  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/json");

  char buffer[20] = " ";
  char* formato = "[\"Oro\", %3.3f]";
  sprintf(buffer, formato, tempC);

  int httpResponseCode = http.POST(buffer);
  Serial.println(httpResponseCode);
  http.end();

  //WIFI
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Se perdió la conexión WiFi. Intentando conectar...");
    WiFi.disconnect();
    WiFi.reconnect();
    digitalWrite(LED_BUILTIN, HIGH);
    delay(500);
  }

  digitalWrite(LED_BUILTIN, LOW);
}