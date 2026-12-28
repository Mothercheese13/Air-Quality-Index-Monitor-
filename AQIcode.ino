#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

#define MQ135 A0
#define DHTPIN 2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27,16,2);

void setup()
{
  lcd.begin(16,2);
  lcd.backlight();

  dht.begin();

  lcd.setCursor(0,0);
  lcd.print("Air Monitor");
  delay(2000);
  lcd.clear();
}

void loop()
{
  int gasValue = analogRead(MQ135);
  float temp = dht.readTemperature();

  String quality;

  if(gasValue < 200)
  {
    quality = "EXCELLENT";
  }
  else if(gasValue < 400)
  {
    quality = "MODERATE";
  }
  else
  {
    quality = "POOR";
  }

  lcd.clear();

  lcd.setCursor(0,0);
  lcd.print("Gas");
  lcd.print(gasValue);

  lcd.setCursor(7,0);
  lcd.print(quality);

  lcd.setCursor(0,1);

  if (isnan(temp)) {
    lcd.print("Temp Error");
  } 
  else {
    lcd.print("Temp:");
    lcd.print(temp);
    lcd.print("C");
  }

  delay(3000);
}


