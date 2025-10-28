#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>

// Wi-Fi credentials
const char* ssid = "bunleab";
const char* password = "12345678";

// Telegram credentials
#define BOTtoken "8035399433:AAG3ENVmnkZUmJmxxp78Hpssv_dDhi1bNE8"
#define CHAT_ID "6002902913"

WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);

const int motionSensor = 27;
const int ledPin = 13;
bool motionDetected = false;

void IRAM_ATTR detectsMovement() {
  motionDetected = true;
}

void setup() {
  Serial.begin(115200);

  pinMode(motionSensor, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW); // LED off

  attachInterrupt(digitalPinToInterrupt(motionSensor), detectsMovement, RISING);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());

  // IMPORTANT: allow insecure TLS
  client.setInsecure();

  bot.sendMessage(CHAT_ID, "Bot started up", "");
}

void loop() {
  if (motionDetected) {
    bot.sendMessage(CHAT_ID, "Motion detected!!", "");
    Serial.println("Motion Detected");


      digitalWrite(ledPin, HIGH);
      delay(200);
      
    
    motionDetected = false;
  } else {
    // Ensure LED is OFF when no motion
     digitalWrite(ledPin, LOW);
      delay(200);
  }
    delay(10); 
}
