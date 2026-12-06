#include <DHT.h>
#include <LiquidCrystal_I2C.h>

#define DHTPIN 2
#define DHTTYPE DHT22

#define TRIG 3
#define ECHO 4
#define BUZZER 5

#define GREEN_LED 6
#define RED_LED 7

#define LDR A0

DHT dht(DHTPIN, DHTTYPE);

LiquidCrystal_I2C lcd(0x27, 16, 2);

float readDistance()
{
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  unsigned long duration =
      pulseIn(ECHO, HIGH, 30000UL);

  if (duration == 0)
    return -1;

  return duration * 0.0343 / 2.0;
}

void setup()
{
  Serial.begin(9600);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  dht.begin();

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("SMART HOME");
  
  lcd.setCursor(0, 1);
  lcd.print("MONITOR SYSTEM");

  delay(2000);
  lcd.clear();
}

void loop()
{
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int lightValue = analogRead(LDR);

  float distance = readDistance();

  bool sensorError =
      isnan(temperature) || isnan(humidity);

  bool alert =
      sensorError ||
      temperature >= 35 ||
      humidity >= 75 ||
      lightValue <= 350 ||
      (distance >= 0 && distance <= 20);

  if (alert)
  {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, HIGH);
  }
  else
  {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER, LOW);
  }

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("T:");

  if (sensorError)
    lcd.print("--");
  else
    lcd.print(temperature, 1);

  lcd.print("C H:");

  if (sensorError)
    lcd.print("--");
  else
    lcd.print(humidity, 0);

  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("Light:");
  lcd.print(lightValue);

  Serial.println("====================");

  Serial.println("SMART HOME MONITOR");

  Serial.print("Temperature: ");
  Serial.println(temperature);

  Serial.print("Humidity: ");
  Serial.println(humidity);

  Serial.print("Light: ");
  Serial.println(lightValue);

  Serial.print("Distance: ");
  Serial.println(distance);

  Serial.print("System Status: ");
  Serial.println(alert ? "ALERT" : "NORMAL");

  delay(2000);
}
