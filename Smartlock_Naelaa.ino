#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// Inisialisasi LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Inisialisasi Servo
Servo servoMotor;

// Pin definitions
const int LED_RED = 2;
const int LED_YELLOW = 3;
const int LED_GREEN = 6;
const int BUTTON_LOCK = 4;
const int BUTTON_UNLOCK = 5;
const int SERVO_PIN = 8;
const int POT_PIN = A0; // Pin Potensiometer

bool isLocked = true;
bool lastButtonLockState = HIGH;
bool lastButtonUnlockState = HIGH;
const unsigned long debounceDelay = 50;

int servoSpeed = 15; 

void setup() {
  // Serial Monitor
  Serial.begin(9600);
  Serial.println("=== Smart Lock System Started ===");
  Serial.println("Potensiometer: Atur Kecepatan Servo");
  
  // Setup LCD
  lcd.init();
  lcd.backlight();
  
  // Setup LED pins
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_YELLOW, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  
  // Setup button pins
  pinMode(BUTTON_LOCK, INPUT_PULLUP);
  pinMode(BUTTON_UNLOCK, INPUT_PULLUP);
  
  // Setup potensiometer pin
  pinMode(POT_PIN, INPUT);
  
  // Setup servo
  servoMotor.attach(SERVO_PIN);
  servoMotor.write(0); // Posisi terkunci
  
  updateDisplay();
  updateLEDs();
}

void loop() {

  int potValue = analogRead(POT_PIN);
  servoSpeed = map(potValue, 0, 1023, 5, 30);
  
  bool buttonLockReading = digitalRead(BUTTON_LOCK);
  bool buttonUnlockReading = digitalRead(BUTTON_UNLOCK);
  
  // === Print Serial Tidak Terlalu Cepat ===
  static unsigned long lastSerialTime = 0;
  const unsigned long serialInterval = 500; // tampil setiap 0.5 detik
  
  if (millis() - lastSerialTime >= serialInterval) {
    lastSerialTime = millis();
    
    Serial.print("Pot: ");
    Serial.print(potValue);
    Serial.print(" | Speed: ");
    Serial.print(servoSpeed);
    Serial.print("ms | LockBtn: ");
    Serial.print(buttonLockReading);
    Serial.print(" | UnlockBtn: ");
    Serial.println(buttonUnlockReading);
  }
  // =========================================

  if (buttonLockReading == LOW && lastButtonLockState == HIGH) {
    delay(debounceDelay);
    if (digitalRead(BUTTON_LOCK) == LOW) {
      Serial.println("Perintah: LOCK");
      lockDoor();
    }
  }
  lastButtonLockState = buttonLockReading;
  
  if (buttonUnlockReading == LOW && lastButtonUnlockState == HIGH) {
    delay(debounceDelay);
    if (digitalRead(BUTTON_UNLOCK) == LOW) {
      Serial.println("Perintah: UNLOCK");
      unlockDoor();
    }
  }
  lastButtonUnlockState = buttonUnlockReading;
  
  delay(100);
}


void lockDoor() {
  if (!isLocked) {
    isLocked = true;
    
    Serial.println("=== MENGUNCI PINTU ===");
    Serial.print("Kecepatan: ");
    Serial.print(servoSpeed);
    Serial.println(" ms/step");
    
    // Animasi LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Closing...");
    lcd.setCursor(0, 1);
    lcd.print("Please Wait");
    
    // LED kuning berkedip
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_YELLOW, HIGH);
      delay(200);
      digitalWrite(LED_YELLOW, LOW);
      delay(200);
    }
    
    // Gerakkan servo perlahan dengan kecepatan dari potensiometer
    int currentPos = servoMotor.read();
    Serial.print("Servo dari posisi ");
    Serial.print(currentPos);
    Serial.println(" ke 0 derajat");
    
    for (int pos = currentPos; pos >= 0; pos -= 5) {
      servoMotor.write(pos);
      delay(servoSpeed); 
    }
    servoMotor.write(0);
    
    Serial.println("Status: TERKUNCI");
    
    updateDisplay();
    updateLEDs();
  } else {
    Serial.println("Sudah terkunci!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Already Locked!");
    delay(2000);
    updateDisplay();
  }
}

void unlockDoor() {
  if (isLocked) {
    isLocked = false;
    
    Serial.println("=== MEMBUKA PINTU ===");
    Serial.print("Kecepatan: ");
    Serial.print(servoSpeed);
    Serial.println(" ms/step");
    
    // Animasi LCD
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Opening...");
    lcd.setCursor(0, 1);
    lcd.print("Please Wait");
    
    // LED hijau berkedip
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_GREEN, HIGH);
      delay(200);
      digitalWrite(LED_GREEN, LOW);
      delay(200);
    }
    
    int currentPos = servoMotor.read();
    Serial.print("Servo dari posisi ");
    Serial.print(currentPos);
    Serial.println(" ke 90 derajat");
    
    for (int pos = currentPos; pos <= 90; pos += 5) {
      servoMotor.write(pos);
      delay(servoSpeed); //
    }
    servoMotor.write(90);
    
    Serial.println("Status: TERBUKA");
    
    updateDisplay();
    updateLEDs();
  } else {
    Serial.println("Sudah terbuka!");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Access Denied");
    lcd.setCursor(0, 1);
    lcd.print("Already Open!");
    delay(2000);
    updateDisplay();
  }
}

void updateDisplay() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMART LOCKER");
  lcd.setCursor(0, 1);
  
  if (isLocked) {
    lcd.print("Status: LOCKED");
  } else {
    lcd.print("Status: UNLOCKED");
  }
}

void updateLEDs() {
  if (isLocked) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN, LOW);
  } else {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_GREEN, HIGH);
  }
}
