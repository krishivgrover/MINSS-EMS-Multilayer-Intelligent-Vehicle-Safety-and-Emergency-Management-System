# Manual bench test plan

Use a low-voltage demonstration load, not a real vehicle. Leave the phone blank for dry runs. Record actual outcomes; the following are expected behaviors, not newly measured results.

| ID | Test | Expected result | Actual |
| --- | --- | --- | --- |
| T01 | Power up with stable sensors | LCD shows alcohol and tilt; buzzer off; demo motor enabled if wiring matches code | Pending |
| T02 | MQ-3 reading at or below 350, tilt within ±45° | No emergency | Pending |
| T03 | MQ-3 reading above 350 with controlled sensor test | Alcohol alert; latch; demo motor off; buzzer on | Pending |
| T04 | Reset; slowly tilt board beyond ±45° | Accident alert; latch; demo motor off; buzzer on | Pending |
| T05 | Maintain triggered state | No repeat SMS attempt in same session | Pending |
| T06 | Test with valid GPS fix and configured consenting contact | One SMS attempt with map link; manually verify reception | Pending |
| T07 | Test with no valid GPS fix and configured contact | One SMS attempt with unavailable-fix message | Pending |
| T08 | Trigger with empty contact config | Local alerts; no SMS sent | Pending |
| T09 | Reset after correcting conditions | Latch clears and normal behavior resumes | Pending |

Test supply stability and relay polarity before connecting the demonstration motor. Verify modem network registration independently. A single SMS attempt is not proof of delivery.
