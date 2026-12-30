#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
// Screen & Touch pins
#define LCD_CS 3
#define LCD_RST 4
#define LCD_DC 5
#define LCD_MOSI 10
#define LCD_SCLK 8
#define TOUCH_SDA 6
#define TOUCH_SCL 7
#define TOUCH_RST 21
#define TOUCH_INT 20

const char* ssid = "Wokwi-GUEST";
const char* password = "";
String calendarURL = "https://script.google.com/macros/s/AKfycbzgv3Zy7ZgguFfc6eYGef2vRxkatrNIBKrpDmC_UV70btDNz97KyApGAZBTgG-VpbL2/exec";
String nextClass = "Loading calendar...";

int timerSeconds = 1500;
unsigned long lastTick = 0;
String mood = "HAPPY";

String verses[] = {
  "Phil 4:13 - I can do all things through Christ who strengthens me.",
  "Jer 29:11 - For I know the plans I have for you, declares the Lord.",
  "Prov 3:5 - Trust in the Lord with all your heart.",
  "Psalm 46:5 - God is within her, she will not fall."
};
int totalVerses = 4;
int currentVerse = 0;

// 
void fetchGoogleCalendar() {
  if (WiFi.status() == WL_CONNECTED) {
  WiFiClientSecure client;
  client.setInsecure();

    HTTPClient http;
    http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
    http.begin(calendarURL);
    int httpCode = http.GET();
    if (httpCode > 0) {
      nextClass = http.getString();
      Serial.println("📅 Google Calendar Synced: " + nextClass);
    } else {
      Serial.println("Calendar sync failed.");
    }
    http.end();
  }
}
// Ore's timer & mood variables
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("Ore is awake! (^ W ^)");
  pinMode(LCD_CS, OUTPUT);
  pinMode(LCD_RST, OUTPUT);
  pinMode(LCD_DC, OUTPUT);

 WiFi.begin(ssid, password);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  fetchGoogleCalendar();

  Serial.println("Verse of the Day: " + verses[currentVerse]);
}

void loop() {
if (millis() - lastTick >=1000) {
  lastTick = millis();
    if (timerSeconds > 0) {
      timerSeconds--;
      Serial.print("Time left: ");
      Serial.print(timerSeconds / 60);
      Serial.print("m ");
      Serial.print(timerSeconds % 60);
      Serial.print("S");

      if (timerSeconds % 10 == 0) {
        currentVerse = (currentVerse + 1) % totalVerses;
        Serial.println("📖 " + verses[currentVerse]);
        Serial.println("📅 Next: " + nextClass);
      }
    } else {
      mood = "SLEEPY";
      Serial.println("Timer done! ( - z -)");
      }
  }
  delay(10);
}
     

