#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

#include "UserManager.h"
#include "AccessControl.h"
#include "EventSystem.h"

#define RST_PIN 9
#define SS_PIN 10

#define LED_RED 6
#define LED_GREEN 7
#define BTN_ADD 4
#define BTN_REMOVE 5

MFRC522 rfid(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo doorServo;

UserManager userManager;
AccessControl access(userManager, 2);

void showLCD(String msg){
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print(msg);
}

void updateLED(){
  if(userManager.getPeopleCount() == 0){
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(LED_RED, LOW);
  }else{
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_RED, HIGH);
  }
}

void openDoor(){
  doorServo.write(90);
  delay(2000);
  doorServo.write(0);
}

void handleEvent(Event e){
  switch(e.type){
    case EVENT_USER_IN:
      Serial.println("User IN");
      showLCD("User IN");
      openDoor();
      break;

    case EVENT_USER_OUT:
      Serial.println("User OUT");
      showLCD("User OUT");
      openDoor();
      break;

    case EVENT_ROOM_FULL:
      Serial.println("Room Full");
      showLCD("Room Full");
      break;

    case EVENT_WRONG:
      Serial.println("Wrong Card");
      showLCD("Wrong Card");
      break;

    case EVENT_USER_ADDED:
      Serial.println("User Added");
      showLCD("User Added");
      break;

    case EVENT_USER_REMOVED:
      Serial.println("User Removed");
      showLCD("User Removed");
      break;
  }

  updateLED();
}

void setup(){
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  lcd.init();
  lcd.backlight();
  showLCD("Scan card");

  doorServo.attach(3);
  doorServo.write(0);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(BTN_ADD, INPUT_PULLUP);
  pinMode(BTN_REMOVE, INPUT_PULLUP);

  updateLED();
}

void loop(){
  if(!rfid.PICC_IsNewCardPresent()) return;
  if(!rfid.PICC_ReadCardSerial()) return;

  byte *uid = rfid.uid.uidByte;

  if(!digitalRead(BTN_ADD)){
    if(userManager.addUser(uid))
      handleEvent({EVENT_USER_ADDED, -1});
    else
      showLCD("Add Fail");
  }

  else if(!digitalRead(BTN_REMOVE)){
    if(userManager.removeUser(uid))
      handleEvent({EVENT_USER_REMOVED, -1});
    else
      showLCD("Remove Fail");
  }

  else {
    Event e = access.handleAccess(uid);
    handleEvent(e);
  }

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
