# Known issues

Issues found in v0.1, and their status in v0.2.

| # | Issue in v0.1 | Status in v0.2 |
|---|---|---|
| 1 | The 10 cm alarm threshold is below the JSN-SR04T's minimum range (about 25 cm), so the alarm could not work reliably. | Removed. The buzzer and V1 alert were dropped. If re-added, the threshold must be based on a fill percentage that stays above the 25 cm minimum range. |
| 2 | A failed sensor reading looked "safe" (buzzer off, V1 = 0) with no message. | Partly fixed. A failure no longer reports "safe", but the reading is skipped silently. The dashboard keeps showing the last value and nothing is printed to Serial. |
| 3 | Distance was stored as `long`, truncating to whole centimeters. | Fixed. Distance is a `float`. |
| 4 | No water level or percentage, only raw distance. | Fixed. Tank fill percentage is calculated from `tankHeight` and sent to V2. |
| 5 | `Blynk.begin()` blocks forever if Wi-Fi never connects. | Open. v0.2 still uses `Blynk.begin()`. |
| 6 | No range validation or smoothing, so one noisy echo goes straight to the dashboard. | Open. Readings outside the sensor's valid range are accepted, and readings are not averaged. |
| 7 | GPIO2 and GPIO5 are strapping pins and can cause boot or upload problems. | Partly fixed. Moved off GPIO2 and GPIO5, but TRIG on GPIO15 is also a strapping pin. It usually works, and GPIO5 or GPIO18 are safer alternatives. |
| 8 | Data is sent even when Blynk is offline, so writes are silently dropped. | Open. Low impact. |
| 9 | Duplicated buzzer/V1 logic and a hardcoded threshold. | Fixed by removing the alert. |

## New limitations in v0.2
- The sensor's 25 cm blind zone means the gauge cannot read above about 87%
  with `tankHeight = 200`. Mount the sensor higher above the full line and
  increase `tankHeight` to match.
- Each measurement is a single reading, so it can be noisy.