#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// Credenciales de tu red Wi-Fi (Asegúrate de que el Redmi 15C comparta en banda 2.4 GHz)
const char* ssid = "REDMI 15C";
const char* password = "12345678A";
String serverName = "http://10.63.5.253:8080/guardarTemperatura"; // Cambia esto a la IP real de tu servidor

#ifndef LED_BUILTIN
    #define LED_BUILTIN 13
#endif

#define PINDATOS 14
OneWire ourWire(PINDATOS); // Protocolo de instalación de sensores de temperatura
DallasTemperature sensors(&ourWire); // Objeto para manejar los sensores de temperatura

float tempC; // Variable para almacenar la temperatura en grados Celsius

void setup()
{
    pinMode(LED_BUILTIN, OUTPUT);
    Serial.begin(115200);
    sensors.begin(); // Inicializar los sensores

    // --- CONFIGURACIÓN Y CONEXIÓN WI-FI ---
    delay(500);
    Serial.println();
    Serial.print("Conectando a la red: ");
    Serial.print(ssid); // Modificado igual al primer código (sin salto de línea)

    // 1. Definir explícitamente modo Estación (cliente)
    WiFi.mode(WIFI_STA);
    // 2. Limpiar cualquier conexión o estado atascado previo
    WiFi.disconnect(true);
    delay(100);

    // 3. Iniciar la conexión Wi-Fi
    WiFi.begin(ssid, password);

    int intentos = 0;
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
        digitalWrite(LED_BUILTIN, HIGH); // Enciende el LED mientras intenta conectar
        intentos++;

        // Si tarda más de 10 segundos, muestra el código de error y reintenta
        if (intentos >= 20) {
            Serial.print("\nNo se pudo conectar. Codigo de estado: ");
            Serial.println(WiFi.status());
            WiFi.disconnect();
            WiFi.begin(ssid, password);
            intentos = 0;
        }
    }
    
    digitalWrite(LED_BUILTIN, LOW); // Apaga el LED al lograr la conexión

    // Conexión establecida (Prints idénticos al primer código)
    Serial.println("\nConectado a la red Wi-Fi");
    Serial.println("Dirección ip asignada");
    Serial.println(WiFi.localIP());
}

void loop()
{
    // --- LECTURA DE TEMPERATURA ---
    sensors.requestTemperatures(); 
    delay(1000); 

    tempC = sensors.getTempCByIndex(0);
    if (tempC != DEVICE_DISCONNECTED_C)
    {
        Serial.println(tempC); // Modificado: solo imprime el valor numérico
    }
    Serial.println("- - -"); // Modificado: tres guiones separados por espacios

    ////////////////////////////////////////////
    // POST
    WiFiClient client;
    HTTPClient http;

    http.begin(client, serverName);
    http.addHeader("Content-Type", "application/json");
    char buffer[20] = " ";
    char* formato = "{\"AZUL\",%3.3f}";
    sprintf(buffer, formato, tempC);
    int httpResponseCode = http.POST(buffer);
    Serial.println(buffer); // Agregado: imprime el JSON enviado igual que el primer código
    Serial.println(httpResponseCode);
    http.end();

    // --- VERIFICACIÓN Y RECONEXIÓN WI-FI ---
    if (WiFi.status() != WL_CONNECTED) 
    {
        Serial.println("Se perdió la conexión Wi-Fi, reconectando..."); // Modificado con acentos exactos
        WiFi.disconnect();
        WiFi.reconnect();
        digitalWrite(LED_BUILTIN, HIGH); // Enciende LED indicando fallo de red
        delay(500);
    }
    digitalWrite(LED_BUILTIN, LOW); // Apaga el LED si la red está estable

    delay(2000); // Pausa antes de la siguiente lectura
}
