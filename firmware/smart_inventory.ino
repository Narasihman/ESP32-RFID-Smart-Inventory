#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// --- Wi-Fi & Google Apps Script Credentials ---
const char* ssid = "************YOUR WIFI ID ****************";
const char* password = "************* YOUR WIFI PASSWORD **********";
String scriptURL = "**************YOUR SCRIPT URL ****** LIKE***https://script.google.com*******";

// --- Pin Definitions ---
#define SS_PIN      5
#define RST_PIN     27
#define BUZZER_PIN  25
#define GREEN_LED   26
#define RED_LED     33

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2); // Change to 0x3F if display stays blank

// --- Predefined Inventory Tag Database ---
struct InventoryItem {
  String uid;
  String name;
};

InventoryItem catalog[] = {
  {"7B 16 75 06", "ESP32_Module"},             // FOR THIS 7B 16 75 06 REPLACE YOUR TAG NUMBER  IN HEXA VALUE
  {"F3 1C FD 31", "Ultrasonic_HC04"},          // SIMILARLY REPLACE YOURS IN HEXA VALUE
  {"E6 F4 A8 E3", "OLED_Display"},             // SIMILARLY REPLACE YOURS IN HEXA VALUE
  {"C3 F5 14 32", "IR_Sensor"}                 // SIMILARLY REPLACE YOURS IN HEXA VALUE
};
const int totalItems = sizeof(catalog) / sizeof(catalog[0]);

void beep(int times, int durationMs) {
  for (int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(durationMs);
    digitalWrite(BUZZER_PIN, LOW);
    if (i < times - 1) delay(80);
  }
}

String lookupItem(String scannedUID) {
  for (int i = 0; i < totalItems; i++) {
    if (scannedUID.equalsIgnoreCase(catalog[i].uid)) {
      return catalog[i].name;
    }
  }
  return "UNKNOWN_TAG";
}

void logToGoogleSheets(String uid, String itemName, String status) {
  if (WiFi.status() != WL_CONNECTED) {
    lcd.clear();
    lcd.print("WiFi Disconnected");
    digitalWrite(RED_LED, HIGH);
    beep(3, 150);
    digitalWrite(RED_LED, LOW);
    return;
  }

  WiFiClientSecure client;
  client.setInsecure(); // Bypass SSL cert check for Google redirects
  HTTPClient http;

  // URL-encode spaces in UID
  String encodedUID = uid;
  encodedUID.replace(" ", "%20");

  String fullURL = scriptURL + "?uid=" + encodedUID + "&item=" + itemName + "&status=" + status;

  lcd.setCursor(0, 1);
  lcd.print("Cloud Syncing...");

  http.begin(client, fullURL);
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  int httpCode = http.GET();
  http.end();

  lcd.setCursor(0, 1);
  if (httpCode > 0) {
    lcd.print("Logged to Cloud ");
    digitalWrite(GREEN_LED, HIGH);
    beep(1, 120);
    delay(1000);
    digitalWrite(GREEN_LED, LOW);
  } else {
    lcd.print("Sync Failed!    ");
    digitalWrite(RED_LED, HIGH);
    beep(2, 200);
    delay(1000);
    digitalWrite(RED_LED, LOW);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Smart Inventory");
  lcd.setCursor(0, 1);
  lcd.print("Connecting WiFi");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }

  SPI.begin();
  rfid.PCD_Init();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Scan RFID Tag...");
  beep(1, 100);
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) {
    return;
  }

  // Build UID string
  String uidStr = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uidStr += "0";
    uidStr += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uidStr += " ";
  }
  uidStr.toUpperCase();

  String itemName = lookupItem(uidStr);
  String status = (itemName == "UNKNOWN_TAG") ? "UNREGISTERED" : "IN_STOCK";

  Serial.println("UID: " + uidStr + " | Item: " + itemName);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(itemName.substring(0, 16));

  if (itemName == "UNKNOWN_TAG") {
    digitalWrite(RED_LED, HIGH);
    beep(2, 100);
    digitalWrite(RED_LED, LOW);
  }

  logToGoogleSheets(uidStr, itemName, status);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  delay(800);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  lcd.setCursor(0, 1);
  lcd.print("Scan RFID Tag...");
}
