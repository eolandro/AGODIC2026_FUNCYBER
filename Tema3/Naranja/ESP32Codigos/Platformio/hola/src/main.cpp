#include "Arduino.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <HTTPClient.h>

//Remplaza con tuz credenciales
const char* ssid = "INFINITUM9CB1_5";
const char* password = "2qt4MP5zf7o";
String serverName = "http://192.168.1.178:8080/guardar_temperatura"; // Cambia con la IP de tu servidor y el puerto que hayas configurado

#ifndef LED_BUILTIN
    #define LED_BUILTIN 13
#endif

#define PINDATOS 4
float tempC; // VARIABLE PARA ALMACENAR LA TEMPERATURA EN GRADOS CELSIUS

OneWire oneWire(PINDATOS); // PARA EL PROTOCOLO DE TRANSMISION DE DATOS

DallasTemperature sensors(&oneWire); // OBJETO PARA COMUNICARNOS CON EL SENSOR DE TEMPERATURA


void setup()
{
  // initialize LED digital pin as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  sensors.begin(); // INICIALIZAMOS EL SENSOR DE TEMPERATURA
  ///////////////////////////////////////////////////////////////////////////////
  //WIFI CODE
  delay(500);
  Serial.println();
  Serial.print("Concetado a la Red: ");
  Serial.println(ssid);

  //Iniciar la conexion WiFI
  WiFi.begin(ssid, password);

  //Esperar hasta que la conexion se establezca
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(" ");
    digitalWrite(LED_BUILTIN, HIGH);
  }
  digitalWrite(LED_BUILTIN, LOW);

  //Confitmar la conexion WiFi
  Serial.println("\n!Conexion WiFi establecida!");
  Serial.print("Direccion IP ASIGNADA: ");
  Serial.println(WiFi.localIP());
}

void loop(){
  sensors.requestTemperatures(); // Send the command to get temperatures
  // wait for a second
  delay(1000);
  // turn the LED off by making the voltage LOW
  tempC = sensors.getTempCByIndex(0);
  if (tempC != DEVICE_DISCONNECTED_C){
    Serial.println(tempC);
  } 
  Serial.println("---");
  ///////////////////////////////////////////////////////////////////////////////
  //POST
  WiFiClient client;
  HTTPClient http;

  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/json");
  char buffer[20] = " ";
  char* formato = " [\"Naranja\",%3.3f] ";
  sprintf(buffer, formato, tempC);
  int httpResponseCode = http.POST(buffer);
  Serial.println(buffer);
  Serial.println(httpResponseCode);
  http.end();
  ///////////////////////////////////////////////////////////////////////////////
  if (WiFi.status() != WL_CONNECTED){ // Check WiFi connection status

    Serial.println("Se perdio conexion WiFi. Intentandi reconcetar... ");
    WiFi.disconnect();
    WiFi.reconnect();
    digitalWrite(LED_BUILTIN, HIGH);
    delay(5000);
  }
  digitalWrite(LED_BUILTIN, LOW);
}