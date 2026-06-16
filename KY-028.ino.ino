#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

String name = "Alain Barsime Candidate Name Example Long";

unsigned long lastUpdate = 0;
unsigned long lastRetry = 0;
float temp = 0;

void scrollText(String text, int row) {
  static int pos = 0;
  static unsigned long lastScroll = 0;

  if (millis() - lastScroll < 300) return;
  lastScroll = millis();

  lcd.setCursor(0, row);

  if (text.length() <= 16) {
    lcd.print(text + "                ");
    return;
  }

  String part = text.substring(pos, pos + 16);
  lcd.print(part + " ");

  pos++;
  if (pos > text.length() - 16) pos = 0;
}

void setup() {
  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
}

void loop() {


  if (millis() - lastUpdate > 2500) {

    float newTemp = dht.readTemperature();


    if (isnan(newTemp) && millis() - lastRetry > 500) {
      delay(50);
      newTemp = dht.readTemperature();
      lastRetry = millis();
    }


    if (!isnan(newTemp)) {
      temp = newTemp;


      Serial.println(temp);

    } else {
     
      Serial.println(temp);  // resend last stable value
    }

    lastUpdate = millis();
  }


  scrollText(name, 0);

  lcd.setCursor(0, 1);
  lcd.print("Temp: ");
  lcd.print(temp);
  lcd.print(" C   ");
}