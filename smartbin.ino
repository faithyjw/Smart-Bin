```cpp
// Libraries that are used
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#define BLYNK_PRINT Serial
#include <DHT.h>
#include <ESP32Servo.h>

char auth[] = "k0uFtHwT58OqimAUX4XB4nYzPnk9arp2";  // Blynk's Authentication Token
const char *ssid = "COG";                         // Wi-Fi
const char *pass = "Frankly4";                    // Wi-Fi Password
const char *server = "api.thingspeak.com";        // ThingSpeak
String apiKey = "7SAV3DBFVG53WR6V";               // ThingSpeak

// DHT11
#define DHTPIN 4      // What digital pin we're connected to DHT11
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Micro Servo Motor
Servo myservo;    // create servo object to control a servo
int pos = 0;      // variable to store the servo position
int servoPin = 5; // Micro Servo Motor's Pin

// Ultrasonic A & B
#define echoPin 32 // Ultrasonic A, Echo 1
#define trigPin 25 // Ultrasonic A, Trig 1
long duration;
int distance;

#define echopin2 21 // Ultrasonic B, Echo 2
#define trigpin2 22 // Ultrasonic B, Trig 2
long duration2;
int distance2;

// LEDs
const int ledgreen = 17;  // initialising LED green to pin 17
const int ledred = 16;    // initialising LED red to pin 16
const int ledblue = 19;   // initialising LED blue to pin 19
const int ledyellow = 0;  // initialising LED yellow to pin 0

// Blynk
BlynkTimer timer;

// Wifi
WiFiClient client;

void setup() {
  // Starts serial communication
  Serial.begin(115200);

  // Blynk
  Blynk.begin(auth, ssid, pass);

  // DHT11
  dht.begin();

  // Piezo
  ledcSetup(0, 1E5, 12);
  ledcAttachPin(2, 0);

  // LEDs
  pinMode(ledblue, OUTPUT);    // sets the LED blue as an ouput
  pinMode(ledred, OUTPUT);     // sets the LED red as an ouput
  pinMode(ledyellow, OUTPUT);  // sets the LED yellow as an ouput
  pinMode(ledgreen, OUTPUT);   // sets the LED green as an ouput

  // Ultrasonic A & B
  pinMode(trigPin, OUTPUT);   // Ultrasonic A, Echo 1
  pinMode(echoPin, INPUT);    // Ultrasonic A, Trig 1

  pinMode(trigpin2, OUTPUT);  // Ultrasonic B, Echo 2
  pinMode(echopin2, INPUT);   // Ultrasonic B, Trig 2

  // Micro Servo Motor; for an accurate 0 to 180 sweep
  ESP32PWM::allocateTimer(0);  // Allow allocation of all timers
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  myservo.setPeriodHertz(50);            // standard 50 hz servo
  myservo.attach(servoPin, 500, 2400);  // attaches the servo on pin 5 to the servo object

  // Wifi
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wifi connecting...");
    delay(500);
  }
  Serial.println("Wifi connected");
}

void loop() {
  Blynk.run();  // Blynk

  // DHT11
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  Blynk.virtualWrite(V3, t);  // Temperature gauge
  WidgetLED led1(V4);         // Temp's LED
  WidgetLED led2(V5);         // Humidity's LED

  // DHT11 output
  if (t > 35) {  // temperature more than 35
    led1.on();   // Blynk's LED turn on
    Blynk.setProperty(V4, "color", "#D3435C");  // change Blynk's LED to red
    Blynk.notify("Hey, your bin has a high temperature!");  // Blynk Phone Notification
    // Blynk Email Notification
    Blynk.email("faith@gmail.com", "Temperature of Smart Bin", "Hey, please check on your smart bin...A high temperature has been detected! Be careful.");
    digitalWrite(ledblue, HIGH);              // LED blue will light up
    Serial.print("Temperature is high: ");    // Printing in Serial Monitor
    Serial.println(t);                        // Printing in Serial Monitor
    ledcWriteTone(0, 800);                    // Piezo buzzer will emit a "siren" noise
    delay(1000);
    uint8_t octave = 1;
    ledcWriteNote(0, NOTE_C, octave);
    delay(1000);
  } else {
    ledcWriteTone(0, 0);  // Piezo buzzer will be quiet
    led1.on();            // Blynk's LED turn on
    Blynk.setProperty(V4, "color", "#23C48E");  // change Blynk's LED back to green
    Serial.print("Temperature is low: ");     // Printing in serial monitor
    Serial.println(t);                        // Printing in serial monitor
    digitalWrite(ledblue, LOW);               // LED blue will not light up
    delay(1000);                              // delay 1 second
  }

  // Humidity
  if (h > 85) {  // Humidity more than 85
    led2.on();   // Blynk's LED turn on
    Blynk.setProperty(V5, "color", "#ED9D00");  // change Blynk's led to orange
    Blynk.notify("Hello, your bin contains wet items!");  // Blynk Phone Notification
    digitalWrite(ledgreen, HIGH);           // LED green will light up
    Serial.print("Humidity is high: ");     // Printing in serial monitor
    Serial.println(t);                      // Printing in serial monitor
  } else {
    led2.on();  // Blynk's LED turn on
    Blynk.setProperty(V5, "color", "#04C0F8");  // change blynk led back to blue
    // Blynk Email Notification
    Blynk.email("faith@gmail.com", "Humidity of Smart Bin", "Hi, your bin has a low humidity. It isn't stinky! Great:)");  // Blynk Email Notification
    digitalWrite(ledgreen, LOW);           // LED green will not light up
    Serial.print("Humidity is low: ");     // Printing in serial monitor
    Serial.println(h);                     // Printing in serial monitor
  }

  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Ultrasonic A, Trig pin1 and Echo pin 1
  digitalWrite(trigPin, LOW);   // clears the trigPin for 2ɥs
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);  // sets the trigPin on HIGH state for 10ɥs
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  duration = pulseIn(echoPin, HIGH);  // Reads the echoPin, returns the sound wave travel time in ɥs
  distance = duration * 0.034 / 2;    // Calculating Distance
  Serial.print("DistanceA: ");        // Printing in Serial Monitor
  Serial.print(distance);             // Printing in Serial Monitor
  Serial.println(" cm");              // Printing in Serial Monitor

  // Micro Servo Motor
  if (distance < 15) {  // distance is more than 15
    Serial.println("Servo Motor is moving");  // Printing in Serial Monitor
    digitalWrite(ledyellow, HIGH);            // LED yellow will light up
    for (pos = 0; pos <= 180; pos += 1) {     // goes from 0 degrees to 180 degrees
      myservo.write(pos);                     // tell servo to go to position in variable 'pos'
      delay(15);                              // waits 15ms for the servo to reach the position
    }
  } else {
    Serial.println("Servo Motor is NOT moving");  // Printing in Serial Monitor
    digitalWrite(ledyellow, LOW);                 // LED yellow will not light up
    for (pos = 180; pos >= 0; pos -= 0) {         // goes from 180 degrees to 0 degrees
      myservo.write(pos);                         // tell servo to go to position in variable 'pos'
      delay(15);                                 // waits 15ms for the servo to reach the position
    }
  }

  // Ultrasonic B, Trig pin 2 and Echo pin 2
  WidgetLCD lcd(V1);  // Blynk's LCD
  digitalWrite(trigpin2, LOW);   // clears the trigpin2 for 2ɥs
  delayMicroseconds(2);
  digitalWrite(trigpin2, HIGH);  // sets the trigpin2 on HIGH state for 10ɥs
  delayMicroseconds(10);
  digitalWrite(trigpin2, LOW);
  duration2 = pulseIn(echopin2, HIGH);  // Reads the echopin2, returns the sound wave travel time in ɥs
  distance2 = duration2 * 0.034 / 2;    // Calculating Distance
  Serial.print("DistanceB: ");          // Printing in Serial Monitor
  Serial.print(distance2);              // Printing in Serial Monitor
  Serial.println(" cm");                // Printing in Serial Monitor

  // Ultrasonic B Output
  if (distance2 < 3) {  // distance is less than 3
    lcd.clear();        // Clear the Blynk's LCD(from any previous text)
    lcd.print(0, 0, "Status:Full");       // Displaying on Blynk LCD first row
    lcd.print(0, 1, "Clear the trash!");  // Displaying on Blynk LCD second row
    Blynk.notify("Hello, please remember to empty your bin!:D");  // Blynk Phone Notification
    // Blynk Email Notification
    Blynk.email("faith@gmail.com", "Status of Smart Bin", "Hello, your bin is full! Please empty it :D");
    Serial.println("Status of bin: Full");  // Printing in Serial Monitor
    digitalWrite(ledred, HIGH);             // LED red turns on
  } else if (distance2 > 10) {
    lcd.clear();        // Clear the Blynk's LCD (from any previous text)
    lcd.print(0, 0, "Status:Empty");      // Displaying on Blynk LCD first row
    lcd.print(0, 1, "It's clean!");       // Displaying on Blynk LCD second row
    Serial.println("Status of bin: Empty");  // Printing in Serial Monitor
    digitalWrite(ledred, LOW);               // LED red doesn't turn on
  } else {
    lcd.clear();        // Clear the Blynk's LCD(from any previous text)
    lcd.print(0, 0, "Status:Half-full");  // Displaying on Blynk LCD first row
    lcd.print(0, 1, "Reaching limit!");   // Displaying on Blynk LCD second row
    Blynk.notify("Hey, your bin is reaching its limit :/");  // Blynk Phone Notification
    // Blynk Email Notification
    Blynk.email("faith@gmail.com", "Status of Smart Bin", "Hey, your bin is going to be full soon :/");
    Serial.println("Status of bin: Half-full");  // Printing in Serial Monitor
    digitalWrite(ledred, LOW);                   // LED red doesn't turn on
  }

  // ThingSpeak
  if (client.connect(server, 80)) {
    String postStr = apiKey;
    // Sending data(Temperature and Humidity from DHT11) to ThingSpeak and displaying it in data visualisations/graphs
    postStr += "&field1=";
    postStr += String(t);
    postStr += "&field2=";
    postStr += String(h);
    postStr += "&field3=";
    postStr += "\r\n\r\n";

    client.print("POST /update HTTP/1.1\n");
    client.print("Host: api.thingspeak.com\n");
    client.print("Connection: close\n");
    client.print("X-THINGSPEAKAPIKEY: " + apiKey + "\n");
    client.print("Content-Type: application/x-www-form-urlencoded\n");
    client.print("Content-Length: ");
    client.print(postStr.length());
    client.print("\n\n");
    client.print(postStr);

    delay(500);  // delay 0.5 seconds
  }
  client.stop();
  delay(1000);  // thingspeak needs minimum 15 sec delay between updates, i've set it to 30 seconds
}

```
