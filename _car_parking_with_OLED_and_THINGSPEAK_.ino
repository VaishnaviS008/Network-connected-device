#include <WiFi.h>
#include <ThingSpeak.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
//WIFI 
const char* ssid = "WIFI_NAME";
const char* password = "WIFI_PASSWORD";
//THINGSPEAK
unsigned long channelID = CHANNEL_ID;
const char* writeAPIKey = "API_ID";
WiFiClient client;
//OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET
);
//SENSORS AND LEDS
const int irPin1 = 33;
const int ledPin1 = 32;
const int irPin2 = 26;
const int ledPin2 = 25;
//PARKING STATUS
int slot1 = 0;
int slot2 = 0;
int availableSlots = 2;
//TIMERS
unsigned long previousUpload = 0;
unsigned long previousWiFiAttempt = 0;
const unsigned long uploadInterval = 20000;
const unsigned long wifiRetryInterval = 10000;
void setup() {
  Serial.begin(115200);
  pinMode(irPin1, INPUT);
  pinMode(ledPin1, OUTPUT);
  pinMode(irPin2, INPUT);
  pinMode(ledPin2, OUTPUT);
  //Initialize OLED
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println("OLED initialization failed!");
    while (true);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  // Initialize WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  // Initialize ThingSpeak
  ThingSpeak.begin(client);
  Serial.println("SmartPark Lite Started");
}
void loop() {
  //READ IR SENSORS
  slot1 = (digitalRead(irPin1) == LOW) ? 1 : 0;
  slot2 = (digitalRead(irPin2) == LOW) ? 1 : 0;
  //CONTROL LEDS
  digitalWrite(ledPin1, slot1);
  digitalWrite(ledPin2, slot2);
  //COUNT AVAILABLE SLOTS 
  availableSlots = 2 - slot1 - slot2;
  //UPDATE OLED
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("SMART PARKING");
  display.setCursor(0, 18);
  display.print("Slot 1: ");
  display.println(slot1 ? "Occupied" : "Vacant");
  display.setCursor(0, 32);
  display.print("Slot 2: ");
  display.println(slot2 ? "Occupied" : "Vacant");
  display.setCursor(0, 48);
  display.print("Available: ");
  display.println(availableSlots);
  display.display();
  // RECONNECTION
  if (WiFi.status() != WL_CONNECTED &&
      millis() - previousWiFiAttempt >= wifiRetryInterval) {
    previousWiFiAttempt = millis();
    Serial.println("Reconnecting to WiFi...");
    WiFi.begin(ssid, password);
  }
  //DATA TO THINGSPEAK
  if (WiFi.status() == WL_CONNECTED &&
      millis() - previousUpload >= uploadInterval) {
    previousUpload = millis();
    ThingSpeak.setField(1, slot1);
    ThingSpeak.setField(2, slot2);
    ThingSpeak.setField(3, availableSlots);
    int response = ThingSpeak.writeFields(
      channelID, writeAPIKey
    );
    if (response == 200) {
      Serial.println("Cloud update successful!");
    } else {
      Serial.print("Cloud update failed. Error: ");
      Serial.println(response);
    }
  }
  //SERIAL MONITOR
  Serial.print("Slot 1: ");
  Serial.print(slot1);
  Serial.print(" | Slot 2: ");
  Serial.print(slot2);
  Serial.print(" | Available: ");
  Serial.println(availableSlots);
}