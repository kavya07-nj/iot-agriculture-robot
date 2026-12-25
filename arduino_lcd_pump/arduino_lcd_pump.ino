#include <LiquidCrystal.h>

#define RELAY_PIN 7

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

String receivedData = "";

void setup()
{
  Serial.begin(9600);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  lcd.begin(16, 2);

  lcd.setCursor(0, 0);
  lcd.print("AGRI ROBOT");

  lcd.setCursor(0, 1);
  lcd.print("READY");

  delay(2000);
  lcd.clear();
}

void loop()
{
  while (Serial.available())
  {
    char c = Serial.read();

    if (c == '\n')
    {
      processData(receivedData);
      receivedData = "";
    }
    else
    {
      receivedData += c;
    }
  }
}

void processData(String data)
{
  data.trim();

  // PUMP ON
  if (data == "PUMPON")
  {
    digitalWrite(RELAY_PIN, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PUMP STATUS");

    lcd.setCursor(0, 1);
    lcd.print("PUMP ON");
  }

  // PUMP OFF
  else if (data == "PUMPOFF")
  {
    digitalWrite(RELAY_PIN, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("PUMP STATUS");

    lcd.setCursor(0, 1);
    lcd.print("PUMP OFF");
  }

  // SENSOR DATA
  else
  {
    lcd.clear();

    int commaPos = data.indexOf(',');

    if (commaPos > 0)
    {
      String line1 = data.substring(0, commaPos);
      String line2 = data.substring(commaPos + 1);

      lcd.setCursor(0, 0);
      lcd.print(line1);

      lcd.setCursor(0, 1);
      lcd.print(line2);
    }
    else
    {
      lcd.setCursor(0, 0);
      lcd.print(data);
    }
  }
}