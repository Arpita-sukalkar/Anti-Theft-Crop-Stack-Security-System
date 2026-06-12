#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "HX711.h"
#include <HardwareSerial.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
#define DT 18
#define SCK 19
HX711 scale;
#define PIR_PIN 23
#define GSM_RX 16
#define GSM_TX 17
HardwareSerial gsm(2);

float initialWeight = 0;
float currentWeight = 0;
float threshold = 50;

bool alertSent = false;
void setup() {
  Serial.begin(115200);
 lcd.init();
  lcd.backlight();
  scale.begin(DT, SCK);
  scale.set_scale(2280.f);
  scale.tare();
 pinMode(PIR_PIN, INPUT);
 gsm.begin(9600, SERIAL_8N1, GSM_RX, GSM_TX);

  lcd.setCursor(0,0);
  lcd.print("Starting...");
  delay(3000);

  initialWeight = scale.get_units(10);

  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Init W:");
  lcd.setCursor(0,1);
  lcd.print(initialWeight / 1000.0);
  lcd.print("kg");

  delay(3000);
}
void loop() {

  currentWeight = scale.get_units(10);
  int motion = digitalRead(PIR_PIN);

  float weightDiff = initialWeight - currentWeight;
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("W:");
  lcd.print(currentWeight / 1000.0);
  lcd.print("kg");

  lcd.setCursor(0,1);
  lcd.print("M:");
  lcd.print(motion);

  Serial.print("Weight: ");
  Serial.println(currentWeight);
  Serial.print("Motion: ");
  Serial.println(motion);
  if ((weightDiff > threshold || motion == 1) && !alertSent) {

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("ALERT!");

    lcd.setCursor(0,1);
    lcd.print("Loss:");
    lcd.print(weightDiff / 1000.0);
    lcd.print("kg");
     makeCall();
  alertSent = true;
  }
  if (weightDiff < threshold && motion == 0) {
    alertSent = false;
  }
 delay(1000);
}
void makeCall() {
  gsm.println("AT");
  delay(2000);
  printResponse();
gsm.println("ATD918767853881;");  
  Serial.println("Calling...");
  delay(15000);  
 gsm.println("ATH");  
}
void printResponse() {
  while (gsm.available()) {
    Serial.write(gsm.read());
  }
}