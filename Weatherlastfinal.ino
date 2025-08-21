#define BLYNK_TEMPLATE_ID "TMPL3j326oRWi"
#define BLYNK_TEMPLATE_NAME "Weather"

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <BlynkSimpleEsp8266.h>

// --- LCD Setup ---
LiquidCrystal_I2C lcd(0x27, 16, 2);

// --- Pin Definitions ---
const int rainAnalogPin = A0;
const int ldrDigitalPin = D6;
#define DHTPIN D2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// --- WiFi & Blynk ---
char auth[] = "hJSvT8xlRpZWTtrK0sLZbVOwKYT4El0Y";
char ssid[] = "vivo T1";
char pass[] = "9123814553";

BlynkTimer timer;

// --- Rocket Animation Characters ---
byte rocketTop[8] = {
  0b00100,
  0b01110,
  0b11111,
  0b10101,
  0b11111,
  0b01110,
  0b01110,
  0b11111
};

byte rocketFire1[8] = {
  0b00100,
  0b01010,
  0b00100,
  0b01010,
  0b00100,
  0b00000,
  0b00000,
  0b00000
};

byte rocketFire2[8] = {
  0b00000,
  0b00100,
  0b01010,
  0b00100,
  0b01010,
  0b00100,
  0b00000,
  0b00000
};

// --- Rocket Boot Animation + Countdown ---
void rocketBootAnimation() {
  lcd.clear();
  lcd.createChar(0, rocketTop);
  lcd.createChar(1, rocketFire1);
  lcd.createChar(2, rocketFire2);

  // Rocket flicker animation
  for (int row = 1; row >= 0; row--) {
    for (int i = 0; i < 2; i++) {
      lcd.clear();
      lcd.setCursor(7, row);
      lcd.write(byte(0)); // Rocket
      lcd.setCursor(7, row + 1);
      lcd.write(byte(i % 2 == 0 ? 1 : 2)); // Fire flicker
      delay(300);
    }
  }

  // Show "Lift Off!"
  lcd.clear();
  lcd.setCursor(3, 0);
  lcd.print("Lift Off!");
  lcd.setCursor(1, 1);
  lcd.print("Weather Monitor");
  delay(1500);

  // Countdown Animation
  for (int i = 3; i > 0; i--) {
    lcd.clear();
    lcd.setCursor(4, 0);
    lcd.print("Starting in");
    lcd.setCursor(7, 1);
    lcd.print(i);
    delay(1000);
  }

  lcd.clear();
}

// --- Sensor Reading & Display ---
void sendSensorData() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  int rainValue = analogRead(rainAnalogPin);
  int ldrState = digitalRead(ldrDigitalPin);

  String rainStatus = (rainValue < 500) ? "Yes" : "No";
  String lightStatus = (ldrState == LOW) ? "Bright" : "Dark";

  // Serial Output
  Serial.print("Temp: "); Serial.print(temp); Serial.println(" C");
  Serial.print("Hum: "); Serial.print(hum); Serial.println(" %");
  Serial.print("Rain: "); Serial.println(rainStatus);
  Serial.print("Light: "); Serial.println(lightStatus);
  Serial.println("============================");

  // Blynk Virtual Pins
  Blynk.virtualWrite(V0, temp);
  Blynk.virtualWrite(V1, hum);
  Blynk.virtualWrite(V2, rainStatus);
  Blynk.virtualWrite(V3, lightStatus);
  Blynk.virtualWrite(V4,rainValue);

  // LCD Display
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("T:");
  lcd.print(temp);
  lcd.print((char)223);
  lcd.print("C H:");
  lcd.print(hum);
  lcd.print("%");

  lcd.setCursor(0, 1);
  lcd.print("R:");
  lcd.print(rainStatus);
  lcd.print(" L:");
  lcd.print(lightStatus);
}

void setup() {
  Serial.begin(9600);
  Wire.begin(D1, D3);  // SDA, SCL
  lcd.begin(16, 2);
  lcd.backlight();
  lcd.clear();

  dht.begin();
  pinMode(ldrDigitalPin, INPUT);

  rocketBootAnimation(); // 🚀 Show boot + countdown
  sendSensorData();      // Show first data immediately

  Blynk.begin(auth, ssid, pass);
  timer.setInterval(3000L, sendSensorData);
}

void loop() {
  Blynk.run();
  timer.run();
}
