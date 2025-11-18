#define BLYNK_TEMPLATE_ID "TMPL67HOYAD_M"
#define BLYNK_TEMPLATE_NAME "safelink handchain"
#define BLYNK_AUTH_TOKEN "eCOR2QAKGKKdIKROKyT9uem4PveCZ90c"

#include <Wire.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <MPU6050.h>

char ssid[] = "Redmi 9A";
char pass[] = "adhi2115";

MPU6050 mpu;

#define MOTION_THRESHOLD 20000  // adjust based on sensitivity
bool motionDetected = false;

void setup() {
  Serial.begin(115200);

  // Connect to WiFi
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  // Connect to Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  // Initialize MPU6050
  Wire.begin();
  mpu.initialize();

  if (!mpu.testConnection()) {
    Serial.println("MPU6050 connection failed!");
    while (1);
  }

  Serial.println("MPU6050 ready!");
}

void loop() {
  Blynk.run();

  int16_t ax, ay, az;
  int16_t gx, gy, gz;

  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  long totalAcceleration = abs(ax) + abs(ay) + abs(az);
  Serial.print("Total Acceleration: ");
  Serial.println(totalAcceleration);

  if (totalAcceleration > MOTION_THRESHOLD && !motionDetected) {
    motionDetected = true;
    Serial.println("Motion Detected!");

    Blynk.logEvent("motion_alert", "Motion Detected!");
    delay(1000);  // debounce delay
  }

  if (totalAcceleration < MOTION_THRESHOLD - 5000) {
    motionDetected = false;
  }

  delay(300); // Read every 300ms
}
