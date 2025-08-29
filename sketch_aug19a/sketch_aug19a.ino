#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Desktop 2557";
const char* password = "12345678";
const char* serverName = "http://192.168.137.121:5000/update";  // Make sure this matches your PC's IP

// Analog pins connected to LDR voltage divider outputs
const int ldrPin1 = 34;
const int ldrPin2 = 32;

int value1 = 0;
int value2 = 0;

void setup() {
  Serial.begin(115200);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Connected to WiFi");
  Serial.print("ESP32 IP Address: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  // Read analog values (0–4095)
  value1 = analogRead(ldrPin1);
  value2 = analogRead(ldrPin2);

  Serial.println("📊 LDR Analog Values:");
  Serial.print("Light 1: "); Serial.println(value1);
  Serial.print("Light 2: "); Serial.println(value2);

  // Send to Flask server
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;  // ✅ create WiFiClient
    HTTPClient http;

    http.begin(client, serverName);  // ✅ pass client here
    http.addHeader("Content-Type", "application/x-www-form-urlencoded");

    String httpRequestData = "value1=" + String(value1) + 
                             "&value2=" + String(value2);

    Serial.println("🔁 Sending data to server...");
    int httpResponseCode = http.POST(httpRequestData);

    if (httpResponseCode > 0) {
      Serial.print("✅ Server Response Code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("❌ Error Sending Data. Code: ");
      Serial.println(httpResponseCode);
    }

    http.end();
  } else {
    Serial.println("❌ WiFi not connected.");
  }

  delay(2000);  // Wait 2 seconds
}
