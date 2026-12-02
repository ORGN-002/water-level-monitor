# Water Level Monitor

An ESP32 measures the distance to the water surface with a JSN-SR04T
waterproof ultrasonic sensor and sends the distance and tank fill percentage
to Blynk over Wi-Fi.

## Hardware
- ESP32 Dev Module
- JSN-SR04T ultrasonic sensor
- 1 kΩ and 2 kΩ resistors (voltage divider)
- Breadboard and jumper wires

## Wiring
| Sensor |              ESP32                |
|--------|-----------------------------------|
|  5V    | 5V (breadboard positive rail)     |
|  GND   | GND (breadboard negative rail)    |
|  TRIG  | GPIO15                            |
|  ECHO  | GPIO17, through a voltage divider |

The ECHO pin outputs 5 V, but ESP32 GPIOs tolerate 3.3 V. Divider: ECHO to
1 kΩ to the ESP32 pin, and from that node 2 kΩ to GND (about 3.3 V).

## Blynk setup
Template: "Water Level Monitor"

|  Pin |     Name     |  Type  | Range | Units |
|------|--------------|--------|-------|-------|
|  V0  |   Distance   | Double | 0-450 |   cm  |
|  V2  | Tank Filling | Double | 0-100 |   %   |

Add a Gauge widget for each datastream, on both the web and mobile dashboards.

## Configuration
Edit these in the sketch:
- `BLYNK_AUTH_TOKEN`, `ssid`, `pass`
- `tankHeight`: distance in cm from the sensor face to the tank bottom

Never commit real credentials.

## How it works
Every 5.5 seconds a `BlynkTimer` triggers a measurement. The sensor is pinged,
the echo time is converted to distance, and the fill percentage is
`(tankHeight - distance) / tankHeight * 100`, clamped to 0-100. Both values
are sent to Blynk. Failed readings are skipped.

## Limitations
- The JSN-SR04T cannot measure closer than about 25 cm, so the water surface
  must stay at least that far below the sensor. With the sensor at the tank
  top the gauge tops out around 87%.
- The buzzer and V1 alert from v0.1 were removed to keep this version simple.
- Single readings are not averaged.

## Troubleshooting
- Wi-Fi must be **2.4 GHz**. The ESP32 cannot see 5 GHz networks.
- Phone hotspots may stop when the phone switches Wi-Fi networks or the screen
  locks. Keep the hotspot screen open, or use a router.
- Disconnect reason `201` means the network was not found, and `36` means the
  access point ended the connection.
- Resets or "Brownout detector" messages indicate a weak USB cable or port.

## Libraries
Blynk (BlynkSimpleEsp32) and the ESP32 Arduino core.