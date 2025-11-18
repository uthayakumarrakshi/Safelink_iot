
#define BLYNK_TEMPLATE_ID "TMPL67HOYAD_M"
#define BLYNK_TEMPLATE_NAME "safelink handchain"
#define BLYNK_AUTH_TOKEN "eCOR2QAKGKKdIKROKyT9uem4PveCZ90c"

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <BlynkSimpleEsp32.h>

// WiFi Configuration
char ssid[] = "Redmi 9A";
char pass[] = "adhi2115";

// Telegram Configuration
#define BOT_TOKEN "7724368964:AAEOAOxhVFkVGuNej8RtLkwZs4waZhGSMwk"
const String CHAT_ID = "5600619450";

// Hardware Pins
#define TOUCH_PIN 4     // TTP223 touch sensor
#define BUZZER_PIN 5    // Buzzer pin

// Timing Constants
const unsigned long BUZZER_DURATION = 500;  // 0.5 second buzzer
const unsigned long ALERT_COOLDOWN = 5000;  // 5 seconds between alerts

// Global Objects
WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);
unsigned long lastTriggerTime = 0;
bool touchDetected = false;

void setup() {
  Serial.begin(115200);
  
  // Initialize hardware
  pinMode(TOUCH_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Connect to WiFi
  Serial.print("Connecting to WiFi...");
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi!");

  // Initialize Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  while (!Blynk.connected()) {
    Serial.println("Waiting for Blynk connection...");
    delay(1000);
  }
  Serial.println("Connected to Blynk!");

  secured_client.setCACert(TELEGRAM_CERTIFICATE_ROOT);
  configTime(0, 0, "pool.ntp.org");
  
  Serial.println("Safety System Ready - Waiting for touch...");
  Serial.println("Test touch sensor now...");
  Serial.println("Current touch state: " + String(digitalRead(TOUCH_PIN)));
}

void loop() {
  Blynk.run();
  
  // Read touch sensor state
  int touchState = digitalRead(TOUCH_PIN);
  
  // Check for touch (LOW means touched)
  if (touchState == LOW && !touchDetected) {
    touchDetected = true;
    handleEmergency();
  } 
  else if (touchState == HIGH) {
    touchDetected = false;
  }
  
  delay(50); // Small delay to prevent bouncing
}

void handleEmergency() {
  unsigned long currentTime = millis();
  
  if (currentTime - lastTriggerTime > ALERT_COOLDOWN) {
    lastTriggerTime = currentTime;
    
    // 1. Immediate physical response
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("EMERGENCY TRIGGERED BY TOUCH!");
    Serial.println("Touch sensor state: LOW (touched)");
    
    // 2. Send Telegram alert
    sendTelegramAlert();
    
    // 3. Send Blynk notification
    sendBlynkNotification();
    
    // Buzzer duration
    delay(BUZZER_DURATION);
    digitalWrite(BUZZER_PIN, LOW);
    
    Serial.println("Touch event handled");
  }
}

void sendBlynkNotification() {
  Serial.println("Sending Blynk notification...");
  
  // Method 1: Virtual Write
  Blynk.virtualWrite(V1, 1);
  delay(100);
  Blynk.virtualWrite(V1, 0);
  
  // Method 2: Event notification
  Blynk.logEvent("touch_alert");
  
  Serial.println("Blynk notification sent");
}

void sendTelegramAlert() {
  String message = "🚨 EMERGENCY ALERT! 🚨\n";
  message += "Touch sensor activated!\n";
  message += "Time: " + getTimeString();
  
  if (bot.sendMessage(CHAT_ID, message, "")) {
    Serial.println("Telegram alert sent!");
  } else {
    Serial.println("Telegram send failed");
  }
}

String getTimeString() {
  time_t now;
  time(&now);
  char timeStr[20];
  strftime(timeStr, sizeof(timeStr), "%H:%M:%S %d/%m/%Y", localtime(&now));
  return String(timeStr);
}

