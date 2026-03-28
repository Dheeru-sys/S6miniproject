#include <HX711.h>
#include <LiquidCrystal.h>

#define DT 3
#define SCK 2
#define MOISTURE_PIN A0

HX711 scale;
LiquidCrystal lcd(7,6,5,4,9,10);

float calibration_factor = -7050;
String message="";

void setup()
{
  lcd.begin(16,2);
  lcd.print("Paddy Monitor");
  delay(2000);
  lcd.clear();

  scale.begin(DT,SCK);
  scale.set_scale(calibration_factor);
  scale.tare();
}

void loop()
{
  float weight = scale.get_units(5);
  if(weight < 0) weight = 0;

  int moistureValue = analogRead(MOISTURE_PIN);

  // calibrated humidity conversion
  int humidity = map(moistureValue,1009,684,0,100);
  humidity = constrain(humidity,0,100);

  lcd.setCursor(0,0);
  lcd.print("Wt:");
  lcd.print(weight,2);
  lcd.print("kg   ");

  // condition: 5% or more = wet
  if(humidity >= 5)
  {
    message = "Humidity: " + String(humidity) + "% Wet Paddy   ";
  }
  else
  {
    message = "Humidity: " + String(humidity) + "% Dry Paddy   ";
  }

  scrollText(message);
}

void scrollText(String text)
{
  for(int i=0;i<text.length()-15;i++)
  {
    lcd.setCursor(0,1);
    lcd.print(text.substring(i,i+16));
    delay(300);
  }
}