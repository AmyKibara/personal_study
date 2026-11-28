#include <Arduino.h> 
#include <LiquidCrystal_I2C.h>

#define I2C_ADDR    0x27
#define LCD_COLUMNS 20
#define LCD_LINES   4

LiquidCrystal_I2C lcd(I2C_ADDR, LCD_COLUMNS, LCD_LINES);

const int EMPTY_LED_PIN = 1;
const int REFILL_LED_PIN = 2;
const int FULL_LED_PIN = 3;


void setup() {
  pinMode(EMPTY_LED_PIN, OUTPUT);
  pinMode(REFILL_LED_PIN, OUTPUT);
  pinMode(FULL_LED_PIN, OUTPUT);
  lcd.init();
  lcd.backlight();
}

void loop() {
  float sensorValue = analogRead(A0);
  float volume = sensorValue / 1024 * 6000; //conversion to litres
  lcd.setCursor(1,0);
  lcd.print("VOLUME: ");
  lcd.print(volume);
  if (volume <= 1000) { // Empty or critically low
    digitalWrite(EMPTY_LED_PIN, HIGH);
    digitalWrite(REFILL_LED_PIN, LOW); // Ensure other LEDs are off
    digitalWrite(FULL_LED_PIN, LOW);
    lcd.setCursor(1,1);
    lcd.print("EMPTY ");
  } else if (volume > 1000 && volume <= 2000) { 
    digitalWrite(EMPTY_LED_PIN, LOW);
    digitalWrite(REFILL_LED_PIN, HIGH);
    digitalWrite(FULL_LED_PIN, LOW);
    lcd.setCursor(1,1);
    lcd.print("REFILL ");
  } else if (volume >= 4500) {
    digitalWrite(EMPTY_LED_PIN, LOW);
    digitalWrite(REFILL_LED_PIN, LOW);
    digitalWrite(FULL_LED_PIN, HIGH);
    lcd.setCursor(1,1);
    lcd.print("FULL  ");
  } else {
    digitalWrite(EMPTY_LED_PIN, LOW);
    digitalWrite(REFILL_LED_PIN, LOW);
    digitalWrite(FULL_LED_PIN, LOW);
    lcd.setCursor(1,1);
    lcd.print("NORMAL ");
  }

  delay(1000); 
} 

//float volume = map(sensorValue, 0, 1023, 0, 6000)