#include <OneWire.h>
#include <DallasTemperature.h>
#include "Arduino.h"
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Telcel-HUAWEI_B311_1C59";
const char* password = "DAJ8R4G40NT";
String serverName = "http://192.168.8.27:8080/guardarTemperatura";


#ifndef LED_BUILTIN
	#define LED_BUILTIN 13
#endif

#define PINDATOS 4

OneWire oneWire(PINDATOS); // Para el protocolo de transmision

DallasTemperature sensors(&oneWire); // objeto para comunicarnos con el sensor

float tempC;

void setup()
{
	// initialize LED digital pin as an output.
	pinMode(LED_BUILTIN, OUTPUT);
	Serial.begin(115200);
	sensors.begin();
	/////////////////////////////////////////////
	// WiFi
	delay(500);
	Serial.println();
	Serial.print("Conectando a la red: ");
	Serial.println(ssid);
	
	// Iniciar la conexión WiFi
	WiFi.begin(ssid, password);
	
	// Esperar hasta que la conexión se establezca
	while (WiFi.status() != WL_CONNECTED) {
		delay(500);
		Serial.print(".");
		digitalWrite(LED_BUILTIN, HIGH);
	}
	digitalWrite(LED_BUILTIN, LOW);
	
	// Confirmación de conexión exitosa
	Serial.println("\n¡Conexión WiFi establecida!");
	Serial.print("Dirección IP asignada: ");
	Serial.println(WiFi.localIP());
	/////////////////////////////////////////////
}

void loop()
{
	// Se solicita a los sensores la medicion de la temperatura
	sensors.requestTemperatures();
	// Tiempo para que los sensores respondan
	delay(1000);
	///////////////////////////////////////////
	// Calcular la temperatura
	tempC = sensors.getTempCByIndex(0);
	if (tempC != DEVICE_DISCONNECTED_C){ // si el dispositivo no se ha desconectado
		Serial.println(tempC);
	}
	Serial.println("--");
	///////////////////////////////////////////
	// POST
	WiFiClient client;
	HTTPClient http;
	
	http.begin(client, serverName);
	http.addHeader("Content-Type", "application/json");
	char buffer[20] = " ";
	char* formato = "[\"Verde\",%3.3f]";
	sprintf(buffer,formato,tempC);
	int httpResponseCode = http.POST(buffer);
	Serial.println(httpResponseCode);
	http.end();
	///////////////////////////////////////////
	if (WiFi.status() != WL_CONNECTED){
		Serial.println("Se perdio la conexión WiFi, Intentandi reconectar...");
		WiFi.disconnect();
		WiFi.reconnect();
		digitalWrite(LED_BUILTIN, HIGH);
		delay(500);
	}
	digitalWrite(LED_BUILTIN, LOW);
	///////////////////////////////////////////
}
