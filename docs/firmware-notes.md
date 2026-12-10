# Firmware notes

## Source and edits

The sketch was recovered from the report annexure (printed pages 37–41). Formatting and a wrapped comment were cleaned up, the hard-coded recipient was moved into a local configuration header, SMS is skipped until configured, and the malformed Google Maps URL was corrected to `https://maps.google.com/?q=latitude,longitude`. The threshold and latch logic are preserved. This is not a byte-identical copy of the original sketch.

## Actual behavior

The sketch wakes MPU6050 via register 0x6B, reads six acceleration bytes from 0x3B, and computes `atan2(ay, az) * 180 / PI`. It processes incoming NMEA characters using TinyGPSPlus. When alcohol is above 350 or absolute tilt is above 45°, it latches the emergency, stops the demonstration motor, sounds the buzzer, writes the reason to the LCD and attempts an SMS. Alcohol has priority when both thresholds are exceeded in the same loop. Reset clears the latch. A valid GPS location may be old; freshness is not checked. If no valid position is available, the SMS includes an unavailable-fix message.

## Known limitations

- The source does not check I2C read length, handle failed IMU initialization or apply filtering/debouncing. A real sensor fault can yield misleading readings.
- It uses one tilt estimate, not validated impact, rollover or crash classification. Speed and independently controlled LEDs mentioned in the report are not implemented in the recovered sketch.
- There is no SMS modem response checking, delivery confirmation, retry strategy or nonblocking GPS processing while sending SMS.
- Default relay behavior is not fail-safe for vehicle use. Never use this in a real vehicle.
- Arduino CLI and target hardware were not available during packaging; compilation and bench operation remain to be verified. No measured performance metrics have been invented.
