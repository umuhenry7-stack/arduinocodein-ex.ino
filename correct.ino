#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

const char* servername = "http://ip/henry/insert.php";
const char* ssid = "IPA4";
const char* password = "123@Muhura";

#define trigpin 5
#define echopin 4

#define greenpin 6
#define redpin 7
#define bluepin 14

void setup() { 
  Serial.begin(115200);
  pinMode(trigpin, OUTPUT);
  pinMode(echopin, INPUT);
  pinMode(greenpin, OUTPUT);
  pinMode(redpin, OUTPUT);
  pinMode(bluepin, OUTPUT);
  
  WiFi.begin(ssid, password);
  Serial.print("connecting to wifi");
  while(WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");  // FIX 1: Changed println to print to keep dots on same line
  }
  Serial.println("connect to wifi");
  Serial.println("ip address:");
  Serial.println(WiFi.localIP());
}

void loop() {
  digitalWrite(trigpin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigpin, HIGH);
  delayMicroseconds(10);  // FIX 2: Changed delay(10) to delayMicroseconds(10) for proper ultrasonic timing
  digitalWrite(trigpin, LOW);
  long duration = pulseIn(echopin, HIGH);
  float distance = duration * 0.034 / 2;
  Serial.print("DISTANCE:");
  Serial.print(distance);
  Serial.println("cm");

  if(WiFi.status() == WL_CONNECTED) {
    HTTPClient nit;
    nit.begin(servername);
    nit.addHeader("Content-Type", "application/json");  // FIX 3: Corrected header spelling (Content-Type not content_type)
    StaticJsonDocument<200> gitego;
    gitego["device_name"] = "esp32_01";
    gitego["intera"] = distance;
    String jsonDoc;
    serializeJson(gitego, jsonDoc);
    int responsecode = nit.POST(jsonDoc);
    Serial.print("responsecode: ");
    Serial.println(responsecode);  // FIX 4: Actually print the response code value, not the string again
    if(responsecode == 200) {  // FIX 5: Check for HTTP 200 OK specifically
      Serial.println("data inserted successful");
    } else {
      Serial.println("server failed");
    }
    
    // FIX 6: LED control logic - moved inside the WiFi block and added proper conditions
    if(distance <= 20) {  // FIX 7: Changed == to <= for practical range detection
      digitalWrite(greenpin, HIGH);
      delay(3500);
      digitalWrite(greenpin, LOW);  // FIX 8: Turn off LED after delay
    } else if(distance <= 40) {  // FIX 9: Added else-if structure properly
      digitalWrite(bluepin, HIGH);
      delay(400);
      digitalWrite(bluepin, LOW);
    } else if(distance <= 60) {
      digitalWrite(redpin, HIGH);
      delay(450);
      digitalWrite(redpin, LOW);
    } else {
      Serial.println("safe on the gate");
      // FIX 10: Ensure all LEDs are off when safe
      digitalWrite(greenpin, LOW);
      digitalWrite(redpin, LOW);
      digitalWrite(bluepin, LOW);
    }
    nit.end();  // FIX 11: Moved nit.end() inside the WiFi block after using it
  } else {
    Serial.println("failed to connect to wifi");
  }
  delay(500);
}