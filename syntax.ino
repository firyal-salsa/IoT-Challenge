#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// Deklarasi pin
#define DHTPIN 4
#define DHTTYPE DHT22

// Inisialisasi sensor & display
DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  
  // Start OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found!");
    while(1);
  }
  
  // Start DHT22
  dht.begin();
  
  // Clear display
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
}

void loop() {
  // Baca sensor
  float temp = dht.readTemperature();
  float humid = dht.readHumidity();
  
  display.setCursor(0,10);
  display.print("Temp: ");
  display.print(temp);
  display.print(" C");
  
  display.setCursor(0,30);
  display.print("Humid: ");
  display.print(humid);
  display.print(" %");
  
  display.display();
  
  // Tampilkan di Serial Monitor juga
  Serial.print("Temperature: ");
  Serial.print(temp);
  Serial.print("°C, Humidity: ");
  Serial.print(humid);
  Serial.println("%");
  
  delay(2000); // Update setiap 2 detik
}