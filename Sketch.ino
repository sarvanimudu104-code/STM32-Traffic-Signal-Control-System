#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------- Pins ----------------
#define RED_LED     PA0
#define YELLOW_LED  PA1
#define GREEN_LED   PA2
#define BUZZER      PA3

#define PED_BUTTON  PC13
#define EMG_BUTTON  PC14

// ---------------- Timing ----------------
const unsigned long GREEN_TIME = 8000;
const unsigned long YELLOW_TIME = 3000;
const unsigned long RED_TIME = 5000;
const unsigned long PED_TIME = 8000;

bool pedestrianRequest = false;
bool emergencyRequest = false;

void setup() {

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(PED_BUTTON, INPUT_PULLUP);
  pinMode(EMG_BUTTON, INPUT_PULLUP);

  digitalWrite(BUZZER, LOW);

  lcd.init();
  lcd.backlight();

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Traffic System");
  lcd.setCursor(0,1);
  lcd.print("Starting...");
  delay(2000);
}

void loop() {

  // ---------------- NORMAL GREEN ----------------
  vehicleGreen();

  unsigned long start = millis();

  while (millis() - start < GREEN_TIME) {

    if (digitalRead(PED_BUTTON) == LOW) {
      pedestrianRequest = true;
      delay(200);
    }

    if (digitalRead(EMG_BUTTON) == LOW) {
      emergencyRequest = true;
      delay(200);
    }

    // Emergency has highest priority
    if (emergencyRequest)
      break;
  }

  // ---------------- PRIORITY ----------------

  if (emergencyRequest) {

    emergencyMode();
    emergencyRequest = false;

    if (pedestrianRequest) {
      pedestrianCrossing();
      pedestrianRequest = false;
    }

    return;
  }

  if (pedestrianRequest) {

    pedestrianCrossing();
    pedestrianRequest = false;
    return;
  }

  // ---------------- NORMAL RED ----------------
  vehicleYellow();
  delay(YELLOW_TIME);

  vehicleRed();
  delay(RED_TIME);
}

//==================================================

void vehicleGreen() {

  digitalWrite(GREEN_LED, HIGH);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("GREEN");
  lcd.setCursor(0,1);
  lcd.print("Vehicles Go");
}

//==================================================

void vehicleYellow() {

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, HIGH);
  digitalWrite(RED_LED, LOW);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("YELLOW");
  lcd.setCursor(0,1);
  lcd.print("Slow Down");
}

//==================================================

void vehicleRed() {

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("RED");
  lcd.setCursor(0,1);
  lcd.print("Vehicles Stop");
}

//==================================================

void pedestrianCrossing() {

  // Finish safely
  vehicleYellow();
  delay(YELLOW_TIME);

  vehicleRed();

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("PEDESTRIAN");
  lcd.setCursor(0,1);
  lcd.print("Walk");

  unsigned long start = millis();

  while (millis() - start < PED_TIME) {

    tone(BUZZER, 1000);
    delay(200);
    noTone(BUZZER);
    delay(300);
  }

  noTone(BUZZER);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Cross End");

  delay(1500);

  vehicleGreen();
}
//==================================================

void emergencyMode() {

  // Safe transition
  vehicleYellow();
  delay(2000);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(RED_LED, HIGH);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("EMERGENCY");
  lcd.setCursor(0,1);
  lcd.print("Priority");

  tone(BUZZER,1500);

  delay(6000);

  noTone(BUZZER);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Emergency");
  lcd.setCursor(0,1);
  lcd.print("Cleared");

  delay(1500);

  vehicleGreen();
}
 
