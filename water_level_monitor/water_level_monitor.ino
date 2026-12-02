#define BLYNK_TEMPLATE_ID "TMPL6higKsiHc"
#define BLYNK_TEMPLATE_NAME "Water Level Monitor"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

const int trigPin = 15;
const int echoPin = 17;
const float tankHeight = 200.0;

BlynkTimer timer;

void sendData()
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 40000UL);
  if (duration == 0) return;

  float distance = duration * 0.0343 / 2.0;
  float percentage = constrain((tankHeight - distance) / tankHeight * 100.0, 0.0, 100.0);

  Serial.println(distance);
  Blynk.virtualWrite(V0, distance);
  Blynk.virtualWrite(V2, percentage);
}

void setup()
{
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  WiFi.setSleep(false);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
  timer.setInterval(5500L, sendData);
}

void loop()
{
  Blynk.run();
  timer.run();
}