#include <WiFi.h>        // For connecting ESP32 to WiFi
#include <ArduinoOTA.h>  // For enabling over-the-air updates
#include <Arduino.h>
uint32_t chipId = 0;

// hotspot-start
const char* ssid = "CMF";  // Change to your WiFi Network name
const char* password = "December";  // Change to your password

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);  // Connect to WiFi - defaults to WiFi Station mode

  // Ensure WiFi is connected
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print("X");
  }
  
  ArduinoOTA.setHostname("esp32ota");
  ArduinoOTA.begin();

  Serial.println("Ready");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println(ESP.getChipModel());
  Serial.println(ESP.getFreeHeap());
  Serial.println(ESP.getSdkVersion());
}
//hotspot-end


void loop() {

  ArduinoOTA.handle();  // Handles a code update request
                        
  for (int i = 0; i < 17; i = i + 8) {
    chipId |= ((ESP.getEfuseMac() >> (40 - i)) & 0xff) << i;
  }

  Serial.printf("ESP32 Chip model = %s Rev %u\n", ESP.getChipModel(), ESP.getChipRevision());
  Serial.printf("This chip has %u cores\n", ESP.getChipCores());
  Serial.print("Chip ID: ");
  Serial.println(chipId);

  delay(3000);

  // All loop you're code goes here.
}





/* The true ESP32 chip ID is essentially its MAC address.
This sketch provides an alternate chip ID that matches
the output of the ESP.getChipId() function on ESP8266
(i.e. a 32-bit integer matching the last 3 bytes of
the MAC address. This is less unique than the
MAC address chip ID, but is helpful when you need
an identifier that can be no more than a 32-bit integer
(like for switch...case).

created 2020-06-07 by cweinhofer
with help from Cicicok */



