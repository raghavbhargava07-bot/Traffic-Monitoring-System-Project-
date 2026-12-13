#include <Arduino.h>

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";


const char* serverName = "https://hwsw-tool-workshop-project.onrender.com//data";

#define TRIG_PIN 5
#define ECHO_PIN 18
#define GREEN_LED 23
#define YELLOW_LED 22
#define RED_LED 21

long duration;
float distance;

String locationID = "A12";
int weatherCode = 1;

// ================= SENSOR =================
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000);
  return duration * 0.034 / 2;
}

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to WiFi!");
}

// ================= LOOP =================
void loop() {

  distance = random(20, 300);   
  
  int vehicleDensity = map(distance, 300, 20, 5, 80);
  int avgSpeed = map(distance, 20, 300, 20, 70);

  String riskLevel;

  if (distance > 150) {
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);
    riskLevel = "LOW";
  } 
  else if (distance > 80) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);
    riskLevel = "MEDIUM";
  } 
  else {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);
    riskLevel = "HIGH";
  }

  // ================= JSON =================
  String jsonData = "{";
  jsonData += "\"location\":\"" + locationID + "\",";
  jsonData += "\"vehicle_density\":" + String(vehicleDensity) + ",";
  jsonData += "\"avg_speed\":" + String(avgSpeed) + ",";
  jsonData += "\"weather_code\":" + String(weatherCode) + ",";
  jsonData += "\"distance\":" + String(distance) + ",";
  jsonData += "\"risk_level\":\"" + riskLevel + "\"}";
  
  Serial.println("Sending Data:");
  Serial.println(jsonData);

  // ================= HTTPS REQUEST =================
  if (WiFi.status() == WL_CONNECTED) {

    WiFiClientSecure client;
    client.setInsecure();   

    HTTPClient https;

    https.begin(client, serverName);
    https.addHeader("Content-Type", "application/json");

    int httpResponseCode = https.POST(jsonData);

    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);

    if (httpResponseCode > 0) {
      String response = https.getString();
      Serial.println("Server response:");
      Serial.println(response);
    } else {
      Serial.println("Error sending request");
    }

    https.end();
  }

  Serial.println("-----------------------------");
  delay(5000);
}