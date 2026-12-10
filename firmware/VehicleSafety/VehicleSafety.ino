// Recovered from the project report annexure; see docs/firmware-notes.md.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SoftwareSerial.h>
#include <TinyGPS++.h>

#if __has_include("config.h")
#include "config.h"
#else
#include "config.example.h"
#endif

// Initialize I2C LCD (Address 0x27, 16 columns, 2 rows)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// SoftwareSerial is exclusively reserved for the GSM module to prevent port conflicts
SoftwareSerial gsmSerial(7, 8); // RX, TX

TinyGPSPlus gps;

// Pin Definitions
const int MQ3_PIN = A0;
const int MOTOR_PIN = 9;
const int BUZZER_PIN = 10; // NEW: Added buzzer control pin

// Threshold limits
const int ALCOHOL_THRESHOLD = 350;
const float TILT_THRESHOLD = 45.0;

// Flag to prevent continuous SMS spamming during an emergency event
bool emergencyTriggered = false;

void setup() {
    pinMode(MOTOR_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT); // Configure buzzer pin as output

    // Normal State: Engine is running, Buzzer is silent
    digitalWrite(MOTOR_PIN, HIGH);
    digitalWrite(BUZZER_PIN, LOW);

    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("System Init...");

    // Initialize Hardware Serial for GPS (Connected to Pins 0 & 1)
    Serial.begin(9600);

    // Initialize Software Serial for GSM
    gsmSerial.begin(9600);

    // Initialize MPU6050 Accelerometer via I2C
    Wire.begin();
    Wire.beginTransmission(0x68);
    Wire.write(0x6B); // Power management register
    Wire.write(0);     // Wake up MPU6050
    Wire.endTransmission(true);

    delay(2000);
    lcd.clear();
}

void loop() {
    // 1. Read MQ-3 Alcohol Sensor
    int alcoholVal = analogRead(MQ3_PIN);

    // 2. Read MPU6050 Accelerometer values
    Wire.beginTransmission(0x68);
    Wire.write(0x3B); // Accel data register
    Wire.endTransmission(false);
    Wire.requestFrom(0x68, 6, true);

    int16_t ax = Wire.read() << 8 | Wire.read();

    int16_t ay = Wire.read() << 8 | Wire.read();
    int16_t az = Wire.read() << 8 | Wire.read();
    // Calculate tilt angle in degrees relative to the horizon
    float angleX = atan2(ay, az) * 180.0 / PI;

    // 3. Process GPS feed from Hardware Serial
    while (Serial.available() > 0) {
        gps.encode(Serial.read());
    }

    // Update local display values continuously if no emergency has occurred
    if (!emergencyTriggered) {
        lcd.setCursor(0, 0);
        lcd.print("Alc: "); lcd.print(alcoholVal);
        lcd.print("   "); // Clear trailing characters
        lcd.setCursor(0, 1);
        lcd.print("Tilt: "); lcd.print(abs(angleX), 0);
        lcd.print(" deg ");

        // Explicitly reinforce normal state while conditions are safe
        digitalWrite(MOTOR_PIN, HIGH);
        digitalWrite(BUZZER_PIN, LOW);
    }

    // 4. Safety Logic & Emergency Intervention
    if (!emergencyTriggered) {
        if (alcoholVal > ALCOHOL_THRESHOLD) {
            handleEmergency("Drunk Driver!");
        }
        else if (abs(angleX) > TILT_THRESHOLD) {
            handleEmergency("Accident Alert!");
        }
    }
}

// Emergency handler to alter hardware states and dispatch alerts
void handleEmergency(String reason) {
    emergencyTriggered = true;

    // Emergency State: Kill the engine, trigger the alarm sound
    digitalWrite(MOTOR_PIN, LOW); // Motor OFF
    digitalWrite(BUZZER_PIN, HIGH); // Buzzer ON

    // Alert UI State
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("!!! ALERT !!!");
    lcd.setCursor(0, 1);
    lcd.print(reason);

    // Dispatch Emergency SMS via GSM Module
    sendEmergencySMS(reason);
}

void sendEmergencySMS(String alertReason) {
    if (EMERGENCY_PHONE[0] == '\0') return; // No SMS until locally configured.
    gsmSerial.println("AT+CMGF=1"); // Set GSM module to Text Mode
    delay(500);

    gsmSerial.print("AT+CMGS=\"");
    gsmSerial.print(EMERGENCY_PHONE);
    gsmSerial.println("\"");
    delay(500);

    // Compose the alert payload text
    gsmSerial.print("Emergency Notification: ");
    gsmSerial.println(alertReason);

    if (gps.location.isValid()) {

        gsmSerial.print("Vehicle Location: https://maps.google.com/?q=");
        gsmSerial.print(gps.location.lat(), 6);
        gsmSerial.print(",");
        gsmSerial.println(gps.location.lng(), 6);
    } else {
        gsmSerial.println("GPS Location Fix: Unavailable at moment of impact.");
    }

    delay(100);
    gsmSerial.write(26); // Sends Ctrl+Z character to transmit the SMS message
    delay(5000);         // Allow buffer time for GSM cellular network transmission
}
