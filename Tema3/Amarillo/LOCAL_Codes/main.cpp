#include <OneWire.h>
#include <DallasTemperature.h>
#include "Arduino.h"
#include "WiFi.h"
#include "HTTPClient.h"


const char* ssid = "SSID DE LA RED WiFi"; // Se reemplaza
const char* password = "CONTRASEÑA DE LA RED WiFi"; // Se reemplaza
String serverName = "http://192.168.1.98:8080/guardarTemperatura"; // Reemplaza con la dirección IP de asignada a la laptop

#ifndef LED_BUILTIN
#define LED_BUILTIN 13
#endif

#define PINDATOS 4

OneWire oneWire(PINDATOS); //Para el protocol de transmisión de datos de los sensores de temperatura
DallasTemperature sensors(&oneWire); //objeto para comunicarnos con el sensor de temperatura

float tempC; //Variable para almacenar la temperatura en grados Celsius



void setup()
{
	pinMode(LED_BUILTIN, OUTPUT);
	Serial.begin(115200);
	// incializamos el sensor de temperatura
	sensors.begin();

	////////////////////////////////////////
	// Conexión a la red WiFi
	Serial.println();
	Serial.print("Conectando a la red WiFi: ");
	Serial.println(ssid);

	//Iniciamos la conexión a la red WiFi
	WiFi.begin(ssid, password);

	//Esperamos hasta que se conecte a la red WiFi
	while (WiFi.status() != WL_CONNECTED) {
		delay(500);
		Serial.print(".");
		digitalWrite(LED_BUILTIN,HIGH);
	}
	digitalWrite(LED_BUILTIN,LOW);

	//Confirmamos que se conectó a la red WiFi
	Serial.println("Conexión establecida!");
	Serial.print("Dirección IP: ");
	Serial.println(WiFi.localIP());
	////////////////////////////////////////
}

void loop()
{
	//Se solicita la temperatura al sensor
	sensors.requestTemperatures();

	//Tiempo para que los sensores puedan responder
	delay(1000);

	//Calcula la temepratura en grados Celsius de nuevo
	tempC = sensors.getTempCByIndex(0);
	 if (tempC != DEVICE_DISCONNECTED_C)
	 {
		Serial.println(tempC);
	 }
	
	Serial.println("---");

	///////////////////////////////////////////

	//POST
	WiFiClient client;
	HTTPClient http;

	// Inicia la conexión HTTP con el servidor Flask
	http.begin(client, serverName);

	http.addHeader("Content-Type", "application/json"); // Especifica que se enviará JSON

	char buffer[20] = " ";
	char* formato = "[\"Amarillo\", %3.3f]";
	sprintf(buffer, formato, tempC); // Formatea la temperatura en JSON
	int httpResponseCode = http.POST(buffer); // Envía la temperatura en formato JSON
	Serial.print(buffer);
	Serial.print(httpResponseCode);
	// Cierra la conexión HTTP
	http.end();


	if (WiFi.status() != WL_CONNECTED) {
		Serial.println("Se perdió la conexión a la red WiFi, se intentará reconectar...");
		
		// Encender el LED porque no hay conexión
		digitalWrite(LED_BUILTIN, HIGH);
		
		WiFi.disconnect();
		WiFi.reconnect();
		
		delay(5000); // Espera 5 segundos antes de evaluar nuevamente
	} else {
		// Asegurar que el LED se apague si SÍ hay conexión
		digitalWrite(LED_BUILTIN, LOW);
	}
	////////////////////////////////////////////
	

}
