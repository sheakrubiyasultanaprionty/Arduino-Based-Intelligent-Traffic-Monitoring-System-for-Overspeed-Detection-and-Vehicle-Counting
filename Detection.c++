#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// Time variables
float timer1;
float timer2;
float Time;

// Flags
int flag1 = 0;
int flag2 = 0;

// Distance settings
const float ACTUAL_DISTANCE = 0.2;
const float SIMULATED_DISTANCE = 5.0;

float speed;

// Pins
int ir_s1 = 2;
int ir_s2 = 3;
int buzzer = 11;

// Car counting
int totalCars = 0;
int overSpeedCars = 0;

bool carCounted = false;

void setup() {

  Serial.begin(9600);

  pinMode(ir_s1, INPUT);
  pinMode(ir_s2, INPUT);
  pinMode(buzzer, OUTPUT);

  lcd.init();
  lcd.backlight();

  // Startup message
  lcd.setCursor(0, 0);
  lcd.print(" Speed Detector ");
  
  lcd.setCursor(0, 1);
  lcd.print("   System ON    ");

  delay(2000);
  lcd.clear();
}

void loop() {

  // First sensor detected
  if (digitalRead(ir_s1) == LOW && flag1 == 0) {

    timer1 = millis();
    flag1 = 1;
  }

  // Second sensor detected
  if (digitalRead(ir_s2) == LOW && flag2 == 0) {

    timer2 = millis();
    flag2 = 1;
  }

  // Both sensors triggered
  if (flag1 == 1 && flag2 == 1 && !carCounted) {

    // Time difference
    if (timer1 > timer2)
      Time = timer1 - timer2;
    else
      Time = timer2 - timer1;

    Time = Time / 1000.0;

    // Speed calculation
    speed = (ACTUAL_DISTANCE / Time);
    speed = speed * (SIMULATED_DISTANCE / ACTUAL_DISTANCE);
    speed = speed * 3.6;

    // Count car
    totalCars++;
    carCounted = true;

    // -----------------------------
    // SERIAL MONITOR OUTPUT
    // -----------------------------

    Serial.print("Speed: ");
    Serial.println(speed, 1);

    // Over speed check
    if (speed > 30) {

      overSpeedCars++;

      Serial.println("Status: OVER SPEED");

    } 
    else {

      Serial.println("Status: NORMAL SPEED");

    }

    Serial.print("Total Cars: ");
    Serial.println(totalCars);

    Serial.print("Over Speed Cars: ");
    Serial.println(overSpeedCars);

    Serial.println();

    // -----------------------------
    // LCD DISPLAY
    // -----------------------------

    lcd.clear();

    // First line → speed
    lcd.setCursor(0, 0);
    lcd.print("Speed:");
    lcd.print(speed, 1);
    lcd.print("km/h");

    // Second line → status
    lcd.setCursor(0, 1);

    if (speed > 30) {

      lcd.print("OVER SPEED");

      digitalWrite(buzzer, HIGH);
      delay(3000);
      digitalWrite(buzzer, LOW);

    } 
    else {

      lcd.print("NORMAL SPEED");

      digitalWrite(buzzer, LOW);
    }

    delay(2000);

    // -----------------------------
    // SHOW TOTAL STATISTICS
    // -----------------------------

    lcd.clear();

    // Show statistics until new car comes
    while (digitalRead(ir_s1) == HIGH &&
           digitalRead(ir_s2) == HIGH) {

      lcd.setCursor(0, 0);
      lcd.print("Total:");
      lcd.print(totalCars);

      lcd.setCursor(0, 1);
      lcd.print("Over:");
      lcd.print(overSpeedCars);
    }

    // Reset values
    speed = 0;

    flag1 = 0;
    flag2 = 0;

    lcd.clear();
  }

  // Ready for next car
  if (digitalRead(ir_s1) == HIGH &&
      digitalRead(ir_s2) == HIGH) {

    carCounted = false;
  }
}
