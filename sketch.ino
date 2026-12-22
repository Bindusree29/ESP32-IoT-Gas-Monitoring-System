#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";

WebServer server(80);

#define MQ2_PIN 34
#define DHT_PIN 4
#define DHT_TYPE DHT22

#define GREEN_LED 19
#define RED_LED 18
#define BUZZER 23

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(0x27, 16, 2);

int gasValue = 0;
float temperature = 0;
float humidity = 0;
bool danger = false;

void setup() {
  Serial.begin(115200);

  pinMode(MQ2_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  dht.begin();

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Gas Monitoring");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");
  delay(2000);
  lcd.clear();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.println(WiFi.localIP());

  server.on("/", HTTP_GET, []() {
    String html = "<html><head>";
    html += "<meta http-equiv='refresh' content='2'>";
    html += "<title>Gas Monitoring</title></head><body>";
    html += "<h1>ESP32 Gas Monitoring Dashboard</h1>";
    html += "<h2>Status: ";
    html += danger ? "DANGER" : "SAFE";
    html += "</h2>";
    html += "<p>Gas Value: " + String(gasValue) + "</p>";
    html += "<p>Temperature: " + String(temperature) + " C</p>";
    html += "<p>Humidity: " + String(humidity) + " %</p>";
    html += "</body></html>";

    server.send(200, "text/html", html);
  });

  server.begin();
  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();

  gasValue = analogRead(MQ2_PIN);
  temperature = dht.readTemperature();
  humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    lcd.clear();
    lcd.print("Sensor Error");
    Serial.println("DHT22 reading failed");

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER, LOW);

    delay(2000);
    return;
  }

  danger = (gasValue > 1800 || temperature > 40);

  digitalWrite(RED_LED, danger ? HIGH : LOW);
  digitalWrite(GREEN_LED, danger ? LOW : HIGH);
  digitalWrite(BUZZER, danger ? HIGH : LOW);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Gas:");
  lcd.print(gasValue);
  lcd.print(" T:");
  lcd.print(temperature, 1);

  lcd.setCursor(0, 1);
  if (danger) {
    lcd.print("DANGER! ");
  } else {
    lcd.print("SAFE    ");
  }

  lcd.print("H:");
  lcd.print(humidity, 0);
  lcd.print("%");

  Serial.print("Gas: ");
  Serial.print(gasValue);
  Serial.print(" | Temp: ");
  Serial.print(temperature);
  Serial.print(" C | Humidity: ");
  Serial.print(humidity);
  Serial.println("%");

  delay(2000);
}
