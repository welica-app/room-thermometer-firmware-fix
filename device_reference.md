# Device reference

| Item | Specification |
| --- | --- |
| Signal source | Fictional integrated room sensor U2. |
| Completion | U2 pin 4 sends a rising SENSOR_DONE edge to controller U1 pin P07. |
| Data | U2 passes the sample ID and its value to U1 over DATA[7:0]. |
| Output | U1 updates the local display D1 in firmware. |
| Clock | Integer milliseconds beginning at 0. The clock does not wrap. |
| Temperature | Signed integers in tenths of a degree Celsius. For example, raw 217 is 21.7 °C. Keep the raw value in the input and checks. |
| Sample window | If a request starts at time t, a sample with the same ID is in time from t through t + 8 ms inclusive. Time out only when the clock is strictly past t + 8 ms. |
| Timeout output | Mark the display stale, meaning it does not have a current reading. Keep the last good value if present. Otherwise show unavailable. A new request alone does not make the display fresh. |
| Other completions | An expired request's sample, or a sample with an unmatched ID, cannot change the value or freshness. |
| Accepted completion | A matching sample in time updates the display value and makes it fresh. |
| Evidence boundary | The host simulator represents timing, IDs and the display. The separate supplied board capture is fictional reference evidence. |

## Fixture format

`case,event_ms,event,request_id,temp_tenths,expect_state,expect_temp_tenths`

| Event | Input fields after event |
| --- | --- |
| REQUEST | Positive request ID. The remaining fields are blank. |
| SAMPLE | Positive request ID and signed raw temperature. The remaining fields are blank. |
| CHECK | Request ID and input temperature are blank. The next field is fresh or stale. The last field is the expected raw value, or blank for unavailable. |

One case per file, in chronological order. Process rows at the same time in their file order. Advance the timeout check to each row's time before processing that row. Each run starts from reset without a stored value. A line of simulator output gives the case, time, expected result, observed result and PASS or FAIL. A failed check returns exit status 1. An invalid fixture returns exit status 2.

## Separate example

In `examples/other_window.csv`, request 71 begins at 12 ms. Its approved window ends at 20 ms. The matching sample at 17 ms makes the value fresh at raw 184. The file shows row order and blank fields.
