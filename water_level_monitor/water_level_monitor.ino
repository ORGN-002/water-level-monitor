#define BLYNK_TEMPLATE_ID "TMPL6higKsiHc"
#define BLYNK_TEMPLATE_NAME "Water Level Monitor"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";

const int trigpin = 2;
const int ecopin = 4;
const int buzzer = 5;

BlynkTimer timer;

void sendDistance()
{
    digitalWrite(trigpin, LOW);
    delayMicroseconds(2);

    digitalWrite(trigpin, HIGH);
    delayMicroseconds(10);

    digitalWrite(trigpin, LOW);

    long time = pulseIn(ecopin, HIGH, 80000);

    if (time > 0)
    {
        long distance = time * 0.034 / 2;
        Serial.print("Distance (cm): ");
        Serial.println(distance);

        Blynk.virtualWrite(V0, distance);

        if (distance < 10)
        {
            digitalWrite(buzzer, HIGH);
            Blynk.virtualWrite(V1, 1);
        }
        else
        {
            digitalWrite(buzzer, LOW);
            Blynk.virtualWrite(V1, 0);
        }
    }
    else
    {
        digitalWrite(buzzer, LOW);
        Blynk.virtualWrite(V1, 0);
    }
}

void setup()
{
    Serial.begin(115200);

    pinMode(buzzer, OUTPUT);
    pinMode(trigpin, OUTPUT);
    pinMode(ecopin, INPUT);

    Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

    timer.setInterval(1500L, sendDistance);
}

void loop()
{
    Blynk.run();
    timer.run();
}
