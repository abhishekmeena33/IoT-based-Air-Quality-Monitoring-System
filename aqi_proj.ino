#define BLYNK_PRINT Serial
#define BLYNK_TEMPLATE_ID "TMPL3U8unVzPk"
#define BLYNK_TEMPLATE_NAME "AQI Measurement"
#define BLYNK_AUTH_TOKEN "4JNlEg3srnAsu40ufSsGs2ycy5ocIYTZ"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <MQ135.h>
#include <DHT.h>
#include <LiquidCrystal.h>

// WiFi Credentials
char ssid[] = "Galaxy S23";   // Your hotspot SSID
char pass[] = "abhishek";     // Your hotspot password

// Define the DHT sensor (using GPIO4)
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Initialize the LCD (pins: RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(19, 23, 18, 17, 16, 15);

// Define the MQ135 sensor (using GPIO34 for ADC)
#define MQ135_PIN 34
MQ135 mq135(MQ135_PIN, 26.01);

BlynkTimer timer;

// Function to read sensors and update both Blynk and the LCD
void sendSensorReadings() {
  // Read sensor values
  double temperature = dht.readTemperature();
  double humidity = dht.readHumidity();
  double airQuality = mq135.getPPM();
  double airQuality2 = mq135.getCorrectedPPM(temperature, humidity);

  // Check if the DHT sensor read was successful
  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("Failed to read from DHT sensor!");
  } else {
    // Debug output on the Serial Monitor
    Serial.print("Temperature (°C): ");
    Serial.println(temperature);
    Serial.print("Air Quality (Corrected, PPM): ");
    Serial.println(airQuality2);

    // Update Blynk virtual pins
    Blynk.virtualWrite(V1, temperature);   // Temperature on V1
    Blynk.virtualWrite(V3, airQuality2);     // Air Quality (corrected) on V3

    // Update the LCD display to show Temperature and Air Quality2
    lcd.clear();  // Clear previous content
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(temperature);
    lcd.print("C");

    lcd.setCursor(0, 1);
    lcd.print("AQ2: ");
    lcd.print(airQuality2);
  }
}

void setup() {
  Serial.begin(115200);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  dht.begin();

  // Initialize the LCD and print a startup message
  lcd.begin(16, 2);
  lcd.print("circuitschools.");

  // Schedule sensor reading every 5000ms (5 seconds)
  timer.setInterval(5000L, sendSensorReadings);
}

void loop() {
  Blynk.run();      // Process Blynk events
  timer.run();      // Run the non-blocking timer that updates sensor readings
}
