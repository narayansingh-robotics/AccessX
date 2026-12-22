#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>
#include <ESP32Servo.h>
#include "config.h"  // local authorized-card config; copy config.example.h to config.h (git-ignored)

const int SS_PIN = 5;
const int RST_PIN = 4;
const int rs= 13;
const int en= 12;
const int d4= 14;
const int d5= 27;
const int d6= 26;
const int d7=25;

const int redPin= 16;
const int greenPin= 17;
const int bluePin= 22;

const int buzzPin= 32;

const int servoPin= 21;
const int LOCK_POSITION = 0;
const int UNLOCK_POSITION = 90;

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

Servo doorServo;

// Authorized card UID lives in config.h, which is git-ignored so the
// credential is never committed. See config.example.h.

void setup() {
  // put your setup code here, to run once;
  Serial.begin(115200);

  lcd.begin(16, 2);
  
  lcd.print("Initializing...");
  delay(2000);

  lcd.clear();
  lcd.print("Scan Your Card");

  SPI.begin();

  rfid.PCD_Init();

  Serial.println("RFID Ready");
  
  pinMode(redPin, OUTPUT);
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT); 
  digitalWrite(redPin,HIGH);
  digitalWrite(bluePin,LOW);
  digitalWrite(greenPin,HIGH);

  pinMode(buzzPin,OUTPUT);
  digitalWrite(buzzPin,HIGH);

  doorServo.attach(servoPin);
  doorServo.write(0);

}

void loop() {
  // put your main code here, to run repeatedly:

  digitalWrite(bluePin, LOW);    
  digitalWrite(redPin, HIGH);    
  digitalWrite(greenPin, HIGH);  


  if (!rfid.PICC_IsNewCardPresent())
    {
        return;
    }

    if (!rfid.PICC_ReadCardSerial())
    {
        return;
    }

  lcd.clear();
  lcd.print("Card Detected");
  lcd.setCursor(0,1);
  lcd.print("Reading UID...");
  delay(2000);

  // Require an exact length match first: a longer UID that merely shares
  // the first bytes must not be granted access.
  bool access = (rfid.uid.size == sizeof(AUTHORIZED_UID));

  for (byte i = 0; access && i < rfid.uid.size; i++)
  {
    if (rfid.uid.uidByte[i] != AUTHORIZED_UID[i])
    {
        access = false;
    }
  }

  if (access)
  {
    lcd.clear();
    lcd.print("Access Granted");
    Serial.println("Access Granted");

    digitalWrite(greenPin,LOW);
    digitalWrite(bluePin,HIGH);
    digitalWrite(redPin,HIGH);
    doorServo.write(UNLOCK_POSITION);
    delay(5000);
    digitalWrite(greenPin,HIGH);
    digitalWrite(bluePin,HIGH);
    digitalWrite(redPin,HIGH);
    doorServo.write(LOCK_POSITION);

  }
  else
  {
    lcd.clear();
    lcd.print("Access Denied");
    Serial.println("Access Denied");
    
    digitalWrite(greenPin,HIGH);
    digitalWrite(bluePin,HIGH);
    digitalWrite(redPin,LOW);
    delay(2000);
    digitalWrite(greenPin,HIGH);
    digitalWrite(bluePin,HIGH);
    digitalWrite(redPin,HIGH);
  }



  lcd.clear();
  lcd.print("Scan Your Card");

  Serial.println("Card Detected!");
  Serial.print("UID: ");

  for (byte i = 0; i < rfid.uid.size; i++)
  {
    Serial.print(rfid.uid.uidByte[i], HEX);
    Serial.print(" ");
  }

  Serial.println();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  
}
