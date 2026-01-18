#include <WiFi.h>
#include <Firebase_ESP_Client.h>

/* WiFi Credentials */
#define WIFI_SSID "wifi_ssid"
#define WIFI_PASSWORD "password"

/* Firebase Credentials */
#define API_KEY "firebase_api"
#define DATABASE_URL "firebase_url"

/* LED Pin */
#define LED_PIN 2   // GPIO 2 (D2)

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  // Connect WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println("\nWiFi Connected");

  // Firebase config
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;
  
  config.signer.test_mode = true;   // 🔥 THIS LINE FIXES THE ERROR

  // Enable anonymous sign-in
auth.user.email = "email_id";
auth.user.password = "email_pass";
configTime(0, 0, "pool.ntp.org", "time.nist.gov");
Serial.print("Waiting for NTP time sync");

time_t now = time(nullptr);
while (now < 8 * 3600 * 2) {
  delay(500);
  Serial.print(".");
  now = time(nullptr);
}
Serial.println("\nTime synced");


  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase Ready");
}

void loop() {
  if (Firebase.RTDB.getBool(&fbdo, "/led")) {
    bool ledState = fbdo.boolData();
digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    Serial.println(ledState ? "LED ON" : "LED OFF");
  } else {
    Serial.println(fbdo.errorReason());
  }

  delay(500); // polling delay
}
