

#include <OneWire.h>
#include <DallasTemperature.h>
#include "Arduino.h"
#include "WiFi.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h> // <-- NUEVO: necesario para HTTPS

// REMPLAZO
const char* ssid = "POCO";
const char* password = "12345678";
String servername = "https://159.65.79.120:6666/isensor"; // <-- NUEVA URL


// en este apartado se pone la llave para que la reconozcael server 
const char* root_ca = R"EOF(-----BEGIN CERTIFICATE-----
MIIEyTCCAzGgAwIBAgIQSkahvx3rXCbX2ZT2kFn4wjANBgkqhkiG9w0BAQsFADB9
MR4wHAYDVQQKExVta2NlcnQgZGV2ZWxvcG1lbnQgQ0ExKTAnBgNVBAsMIEx1aUdS
RGlvQGRlYmlhbi1zLTF2Y3B1LTFnYi1zZm8yMTAwLgYDVQQDDCdta2NlcnQgTHVp
R1JEaW9AZGViaWFuLXMtMXZjcHUtMWdiLXNmbzIwHhcNMjYxMTIwMjIyMjMwWhcN
MzYxMTIwMjIyMjMwWjB9MR4wHAYDVQQKExVta2NlcnQgZGV2ZWxvcG1lbnQgQ0Ex
KTAnBgNVBAsMIEx1aUdSRGlvQGRlYmlhbi1zLTF2Y3B1LTFnYi1zZm8yMTAwLgYD
VQQDDCdta2NlcnQgTHVpR1JEaW9AZGViaWFuLXMtMXZjcHUtMWdiLXNmbzIwggGi
MA0GCSqGSIb3DQEBAQUAA4IBjwAwggGKAoIBgQC21pSXhQTc22RgyxS3J4YxU0ec
q+pFilGe1W/wnyR7fZAaz9lAReuMZSYLF+/ycNSJRs82vBsWT9uFRAATsdCDbSRh
dEi9nNjRPHqfwSGm8+TtKIT/7poJ3q3C0H2OkuBL8f7ciYjfJjgIHFOzzuOZrqhr
oaDk9N8YCqktr8iWW2DN4o4kwzd2CJOGNiSOxjMyh/tu5YSntSMJBqbsOFHfUtso
kqycbWonp6RLwQrFvIgakMCy6qCC4XeMN3TjwiF/rzO3FHghidHxMco5kkMmi7jM
0tgLxA2ow8OuJwoDb6t1RMFjh74nylr4ChA3FI+9dxwmJ/HFWGyBB3CGrXOX+Pad
MgH7CVRCLOeKNfdO4DvJC8wNrlijHcyrcbDYTFZmM+TkUI1qxWhFlm152Sv5LN2U
cUfFDA00Gl1kdpHVJCXFyVW4dU9Y9FuPLgwRW4vgeb8qJXF2lYy8oM8Ke/FBoOg7
UOIik13zsqiVQROh6Y1czY/q1oi5RWTPco4DsaUCAwEAAaNFMEMwDgYDVR0PAQH/
BAQDAgIEMBIGA1UdEwEB/wQIMAYBAf8CAQAwHQYDVR0OBBYEFCXfuVS6aCuzSPA1
gGAGMRnYEP0xMA0GCSqGSIb3DQEBCwUAA4IBgQCwGCo5yQXbKw8pm+YM1iYsBhRK
LcXfllRFufjqE1Ke3TK21rx33noWCHzVDyHzyjFrArgMuf8zRf9YQ5uZvOZak/Je
hETFgacXFhKvqcWq3xzz7kn+5VRduncmKwfMO4iq3wMjTljKKLZUlCYNWL6d9dJk
34GdAS5Yc48d7wyRuZmcr7m4Bq1TaZPcv2wGKy3I2zNppdwOS+vfG5R99uE0iDXQ
R5QZf0k63QXt+NqI04KAmR5WHEyWdhJLJI+LR2fjlbAxxOB393eSXACFfUkxlMo2
lk2m0mQrlzZN0MMFuCjrbDGqNe16eQy8Srp60Floap1eqeBFD0tF23gM9t5U1Yz1
42TmWG3cBzoKNMsGj4EuWUcRIptPl/tVXwNsCD4ocqjny4H0qltP4FflxSZWAWc8
fwbRj9O63C+4fHJFYJZzTVyNsY05g0jvwDs/EsqxCOt4NqmMlxDIxUmjwKIyS1q9
ug4kFWdJjyIg0rNv9M6EFwxNZuHwf3nht3rETS0=
-----END CERTIFICATE-----)EOF";

#ifndef LED_BUILTIN
  #define LED_BUILTIN 13
#endif

#define PINDATOS 4

float tempC;

OneWire oneWire(PINDATOS);
DallasTemperature sensors(&oneWire);

void setup()
{
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.begin(115200);
  sensors.begin();

  delay(500);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nconexion wifi exitosa");
  Serial.print("direccion ip asignada: ");
  Serial.println(WiFi.localIP());
}

void loop()
{
  sensors.requestTemperatures();
  delay(1000);

  digitalWrite(LED_BUILTIN, HIGH);
  Serial.println("On");
  tempC = sensors.getTempCByIndex(0);
  if (tempC != DEVICE_DISCONNECTED_C){
    Serial.println(tempC);
  }

  sensors.requestTemperatures();
  delay(1000);

  digitalWrite(LED_BUILTIN, LOW);
  Serial.println("Off");
  tempC = sensors.getTempCByIndex(0);
  if (tempC != DEVICE_DISCONNECTED_C){
    Serial.println(tempC);
  }
  delay(1000);

if(WiFi.status() == WL_CONNECTED){
    Serial.println("Enviando datos al servidor...");

    WiFiClientSecure client;
    client.setCACert(root_ca);       // <-- Certificado validado de nuevo
    client.setHandshakeTimeout(30);

    HTTPClient http;
    http.useHTTP10(true);
    http.setReuse(false);
    http.setTimeout(15000);
    http.begin(client, servername);
    http.addHeader("Content-Type", "application/json");

    char buffer[40];
    const char* formato = "[\"Ladrillo\", %.2f]";
    sprintf(buffer, formato, tempC);

    int httpResponseCode = http.POST(String(buffer));
    Serial.print("Enviado: ");
    Serial.println(buffer);
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    http.end();
  }

  digitalWrite(LED_BUILTIN, LOW);
}