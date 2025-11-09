#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// WiFi credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// OLED settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Joke API URL
const char* jokeAPI = "https://icanhazdadjoke.com/";

// Time interval to fetch a new joke (milliseconds)
unsigned long interval = 15000; // 15 seconds
unsigned long previousMillis = 0;

void setup() {
  Serial.begin(115200);

  // Connect to WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" connected");

  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for(;;);
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0,0);
  display.println("Joke Teller");
  display.display();
  delay(2000);
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    fetchAndDisplayJoke();
  }
}

void fetchAndDisplayJoke() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(jokeAPI);
    http.addHeader("Accept", "application/json");
    
    int httpResponseCode = http.GET();
    if (httpResponseCode > 0) {
      String payload = http.getString();
      Serial.println(payload);

      // Parse JSON
      StaticJsonDocument<512> doc;
      DeserializationError error = deserializeJson(doc, payload);
      if (!error) {
        const char* joke = doc["joke"];
        
        // Display joke on OLED
        display.clearDisplay();
        display.setCursor(0,0);
        display.setTextSize(1);
        display.setTextColor(SSD1306_WHITE);

        String jokeStr = String(joke);
        int lineHeight = 10;
        int y = 0;
        while (jokeStr.length() > 0 && y < SCREEN_HEIGHT) {
          int splitIndex = jokeStr.indexOf(' ', 20);
          if(splitIndex == -1) splitIndex = jokeStr.length();
          String line = jokeStr.substring(0, splitIndex);
          display.setCursor(0, y);
          display.println(line);
          jokeStr = jokeStr.substring(splitIndex + 1);
          y += lineHeight;
        }

        display.display();
      }
    } else {
      Serial.println("Error on HTTP request");
    }
    http.end();
  } else {
    Serial.println("WiFi Disconnected");
  }
}
