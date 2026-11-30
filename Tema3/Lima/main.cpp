#include "Arduino.h"
#include <OneWire.h>
#include <DallasTemperature.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>


const char * ssid = "INFINITUMC963";
const char* password = "6tgAddsdQx";
String serverName = "http://138.68.46.218:6666/isensor";


#ifndef LED_BUILTIN
  #define LED_BUILTIN 13
#endif

#define PINDATOS 4

OneWire oneWire(PINDATOS); //Protocolo de trasmision
DallasTemperature sensors(&oneWire); //Objeto para comunicarnos con el sensor
float tempC;

void setup()
{
  // initialize LED digital pin as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  //Inicializar los sensores
  sensors.begin();
 

  /////////////////////////  CODIGO DE WIFI//////////////////////////

  Serial.println();
  Serial.print("Conectando a la red: ");
  Serial.println(ssid);

  
  //iniciar la conexion wifi
  WiFi.begin(ssid, password);

  //esperar hasta que la conexion se estrablezca
  while (WiFi.status() !=  WL_CONNECTED){
    delay(500);
    Serial.print(".");
    digitalWrite(LED_BUILTIN, HIGH);
  }
  digitalWrite(LED_BUILTIN, LOW);

  //confirmacion de conexion exitosa
  Serial.println("\nConexion wifi establecida");
  Serial.print("Direccion ip asignada");
  Serial.println(WiFi.localIP());

}

  /////////////////////////////////////////////////////////////

void loop()
{
  // turn the LED on (HIGH is the voltage level)

  //Se solicita  a lo sensores la medicion de tempetarura

  sensors.requestTemperatures(); // Send the command to get temperatures

  //Tiempo para que lo sensores respondan
  delay(1000);

  //Calcular la temperatura
  tempC = sensors.getTempCByIndex(0);
  if (tempC != DEVICE_DISCONNECTED_C){
    Serial.println (tempC);
  }
  Serial.println("...");

  ////////////////////////////////////////////////////////////////////////////////////

//POST

  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;

  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/json");
  char buffer[32] = "";
  const char* formato = "[\"Lima\",%3.3f]";
  snprintf(buffer, sizeof(buffer), formato, tempC);
  int httpResponseCode = http.POST(buffer);
  Serial.println(buffer);
  Serial.println(httpResponseCode);
  http.end();



  ////////////////////////////////////////////////////////////////////////////////////

  if(WiFi.status() != WL_CONNECTED){
    Serial.println("Se perdio la conexion wifi, intentando reconectar...");
    WiFi.disconnect();
    WiFi.reconnect();
    digitalWrite(LED_BUILTIN, HIGH);
    delay(5000);
  }
  digitalWrite(LED_BUILTIN, LOW);

  ///////////////////////////////////////////////////////////////////////////////////

}