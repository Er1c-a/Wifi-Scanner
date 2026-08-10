#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <WiFi.h>

#define BUTTON_PIN 4

uint8_t lcdAddress = 0x27;
LiquidCrystal_I2C* lcd;

const char* targetSSID = "824 Wi-Fi"; // <-- set network name

bool scanAllMode = true; // true = scan all networks, false = target one SSID

int buttonState = HIGH;
int lastRawReading = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void scanI2C() {
  Serial.println("Scanning I2C...");
  bool found = false;
  for (byte addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found device at 0x");
      Serial.println(addr, HEX);
      lcdAddress = addr;
      found = true;
    }
  }
  if (!found) {
    Serial.println("No I2C devices found - check wiring.");
  }
}

void checkButton() {
  int reading = digitalRead(BUTTON_PIN);

  if (reading != lastRawReading) {
    lastDebounceTime = millis(); 
  }

  if ((millis() - lastDebounceTime) > debounceDelay) {
    if (reading != buttonState) {
      buttonState = reading;

      if (buttonState == LOW) { // only toggle on press, not release
        scanAllMode = !scanAllMode;
        lcd->clear();
        lcd->setCursor(0, 0);
        lcd->print(scanAllMode ? "Mode: Scan All" : "Mode: Target");
        delay(800);
      }
    }
  }

  lastRawReading = reading;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  scanI2C();

  lcd = new LiquidCrystal_I2C(lcdAddress, 16, 2);
  lcd->init();
  lcd->backlight();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  lcd->setCursor(0, 0);
  lcd->print("WiFi Scanner");
  delay(1000);
}

void loop() {
  checkButton();

  if (scanAllMode) {
    int n = WiFi.scanNetworks();

    if (n == 0) {
      lcd->clear();
      lcd->setCursor(0, 0);
      lcd->print("No networks");
    } else {
      for (int i = 0; i < n; i++) {
        checkButton();
        if (!scanAllMode) return;

        lcd->clear();
        lcd->setCursor(0, 0);
        lcd->print(WiFi.SSID(i).substring(0, 16));

        lcd->setCursor(0, 1);
        lcd->print("Signal: ");
        lcd->print(WiFi.RSSI(i));
        lcd->print(" dBm");

        delay(2000);
      }
    }
    delay(1000);

  } else {
    int n = WiFi.scanNetworks();
    bool found = false;

    for (int i = 0; i < n; i++) {
      if (WiFi.SSID(i) == targetSSID) {
        lcd->clear();
        lcd->setCursor(0, 0);
        lcd->print(targetSSID);

        lcd->setCursor(0, 1);
        lcd->print("Signal: ");
        lcd->print(WiFi.RSSI(i));
        lcd->print(" dBm");

        found = true;
        break;
      }
    }

    if (!found) {
      lcd->clear();
      lcd->setCursor(0, 0);
      lcd->print(targetSSID);
      lcd->setCursor(0, 1);
      lcd->print("Not found");
    }

    delay(1000);
  }
}