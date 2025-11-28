/*****************************************************
Project : DETEKSI GAS BERBASIS IoT WITH TELEGRAM 
Version : 1.1
Date    : 1/06/2024
Author  : Karel
Comments: updated -

Chip type               : ESP8266
Board type              : WEMOS D1 Mini
Program type            : Application
AVR Core Clock frequency: 16,000000 MHz
*****************************************************/


#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

#define DHT_SENSOR_PIN  D7 // The ESP8266 pin D7 connected to DHT22 sensor
#define DHT_SENSOR_TYPE DHT22

DHT dht(DHT_SENSOR_PIN, DHT_SENSOR_TYPE);

#define buzzer D6
#define led D7
#define gas_analog A0  
 

int gassensorAnalog;

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 

#define OLED_RESET     -1 
#define SCREEN_ADDRESS 0x3C
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Wifi network station credentials
#define WIFI_SSID "Husna"
#define WIFI_PASSWORD "sabrina0912"
// Telegram BOT Token (didapat dari  Botfather)
#define BOT_TOKEN "7122038923:AAHN-W8oKG6fT3_hjlIrTmZFyst0pZUtxpg"
// Use @myidbot (IDBot) - didapat dari IDBot - gunakan /getid untuk mendapatkan id
// dan juga isi dengan /start untuk memulainya
// message you
#define CHAT_ID "1345949290"

const unsigned long BOT_MTBS = 1000; // mean time between scan messages

unsigned long bot_lasttime; // last time messages' scan has been done
X509List cert(TELEGRAM_CERTIFICATE_ROOT);
WiFiClientSecure secured_client;
UniversalTelegramBot bot(BOT_TOKEN, secured_client);



void setup() {
  Serial.begin(115200);
  dht.begin(); // initialize the DHT sensor
  pinMode(buzzer,OUTPUT);
  pinMode(led,OUTPUT);
  pinMode(gas_analog,INPUT);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); // Don't proceed, loop forever
  }
  display.clearDisplay();
  display.display();
  delay(1000); 
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(20, 0);
  display.println(F("Selamat Datang"));
  display.setCursor(35, 15);
  display.println(F("Uprak KWU"));
  display.setTextSize(2);
  display.setCursor(5, 30);
  display.println(F("SMART IOT"));
  display.display();
  delay(2000);
   // attempt to connect to Wifi network:
  configTime(0, 0, "pool.ntp.org");      // get UTC time via NTP
  secured_client.setTrustAnchors(&cert); // Add root certificate for api.telegram.org
  display.setTextSize(1);
  display.setCursor(0, 55);
  Serial.print("Connecting to Wifi SSID ");
  Serial.print(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print(".");
    display.print(F("."));
     display.display();
    delay(500);
  }
  Serial.print("\nWiFi connected. IP address: ");
  Serial.println(WiFi.localIP());
  digitalWrite(led, HIGH);
  

  // Check NTP/Time, usually it is instantaneous and you can delete the code below.
  Serial.print("Retrieving time: ");
  time_t now = time(nullptr);
  while (now < 24 * 3600)
  {
    Serial.print(".");
    delay(100);
    now = time(nullptr);
  }
  Serial.println(now);

  
  display.display();
  delay(2000);
  display.clearDisplay();

}

void loop() {
  float t = dht.readTemperature();
  Serial.print("Suhu saat ini : ");
  Serial.print(t);
  Serial.println(" *C");
  float h = dht.readHumidity();
  Serial.print("Kelembapan saat ini : ");
  Serial.print(t);
  Serial.println(" %");
  if (t > 37.00) {
    bot.sendChatAction(CHAT_ID, "Sedang mengetik...");
    Serial.print("Suhu saat ini : ");
    Serial.println(t);
    delay(3000);
    String suhu = "Intensitas suhu : ";
    suhu += int(t);
    suhu += " *C\n";
    suhu += "Suhu maksimal\n";
    bot.sendMessage(CHAT_ID, suhu, "");
    Serial.print("Mengirim data sensor ke telegram");
  }
  if (millis() > bot_lasttime) {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    while (numNewMessages) {
      Serial.println("Memeriksa Respon");
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    bot_lasttime = millis();
  }
  
  Serial.println(gassensorAnalog);
  float humi  = dht.readHumidity();
  // read temperature in Celsius
  float temperature_C = dht.readTemperature();
  // read temperature in Fahrenheit
  float temperature_F = dht.readTemperature(true);
  // put your main code here, to run repeatedly:
  gassensorAnalog = analogRead(gas_analog);
  //  Serial.print("Gas Sensor: ");
  // Serial.println(gassensorAnalog);
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(15, 0);
  display.println(F("Smaltha Of Think"));
  display.setCursor(25, 15);
  display.println(F("Gas Detected"));
  display.setTextSize(2);
  display.setCursor(50, 30);
  display.println(gassensorAnalog);
  display.setTextSize(1);
  display.setCursor(22, 55);
  display.println(F("SMALTHA ROBOTIK"));
  display.display();
  display.clearDisplay();

  if (gassensorAnalog>500)
  {
    digitalWrite(buzzer, HIGH);
    delay(500);
    digitalWrite(buzzer, LOW);
    delay(500);
    digitalWrite(buzzer, HIGH);
    delay(500);
    digitalWrite(buzzer, LOW);
    delay(500);
    digitalWrite(buzzer, HIGH);
    delay(500);
    digitalWrite(buzzer, LOW);
    delay(500);
    display.setTextSize(1);
    display.setCursor(30, 15);
    display.println(F("Send Message"));
    display.setTextSize(2);
    display.setCursor(25, 35);
    display.println(F("Bahaya"));
    display.display();

    String welcome = "Halo Smaltha_IoT,\n\n";

    welcome += "Peringatan Dini Ada Gas Bocor!\n";

    welcome += "Mohon tetap waspada dan amankan diri Anda!!\n\n";
    welcome += "Salam,\n";
    welcome += "SMALTHA ROBOTIK\n";
    bot.sendMessage(CHAT_ID, welcome, "");


  }  
  else
  {
    
  }
}
void handleNewMessages(int numNewMessages) {
  Serial.println("Pesan baru...");
  Serial.println(String(numNewMessages));
  for (int i = 0; i < numNewMessages; i++) {
    String chat_id = String(bot.messages[i].chat_id);
    String text = bot.messages[i].text;
    if (text == "/cekSuhu") {
      delay(2000);
      float t = dht.readTemperature();
      float temperature_F = dht.readTemperature(true);
      String suhu = "Suhu sekarang : ";
      suhu += int(t);
      suhu += " *C\n";
      suhu += int(temperature_F);
      suhu += " *F";
      bot.sendMessage(CHAT_ID, suhu, "");
    }
    else if (text == "/cekHum") {
      delay(2000);
      float h = dht.readHumidity();
      String hum = "Hum sekarang : ";
      hum += int(h);
      hum += " %";
      bot.sendMessage(CHAT_ID, hum, "");
    }
    else if (text == "/cekGas") {
      delay(2000);
      gassensorAnalog = analogRead(gas_analog);
      String gas = "Gas Detected : ";
      gas += int(gassensorAnalog);
      gas += " %";
      bot.sendMessage(CHAT_ID, gas, "");
      }
    else if (text == "/start") {
      String welcome = "Perintah : \n";
      welcome += "/cekGas\n";
      welcome += "/cekSuhu\n";
      welcome += "/cekHum";
      bot.sendMessage(CHAT_ID, welcome);
    }
  }
}
