# Architecture & Timing Specification

## 5-Phase State Machine (`11.5 s` Full Cycle)

| Phase | Serial Telemetry | `D8` (Red) | `D10` (Yellow) | `D12` (Green) | Duration | Purpose |
| :---: | :--- | :---: | :---: | :---: | :---: | :--- |
| **1** | `State: RED` | `HIGH` | `LOW` | `LOW` | `3000 ms` | Full traffic stop |
| **2** | `State: RED + YELLOW` | `HIGH` | `HIGH` | `LOW` | `1000 ms` | Pre-green get-ready signal |
| **3** | `State: GREEN` | `LOW` | `LOW` | `HIGH` | `3000 ms` | Clear traffic go |
| **4** | `State: GREEN BLINK` | `LOW` | `LOW` | `3 × (500ms LOW / 500ms HIGH)` | `3000 ms` | End-of-green warning blink |
| **5** | `State: YELLOW` | `LOW` | `HIGH` | `LOW` | `1500 ms` | Stop-warning before Red |

> **Regional Note:** Phase 2 (`Red + Yellow` before Green) follows the UK/European convention. To switch to standard US/India `Red → Green → Yellow → Red` sequence, remove lines 27–30 (`digitalWrite(YELLOW_PIN, HIGH); delay(1000);`) in [`traffic_light.ino`](../traffic_light/traffic_light.ino).

![Traffic Light Signal Timing Diagram](images/timing-diagram.png)

---

## Verified Build & Hardware Test Results

### Compilation (`arduino:avr:uno`)
- **Flash Storage:** `2,332 bytes` (`7%` of `32,256 bytes` max)
- **Global SRAM:** `296 bytes` (`14%` of `2,048 bytes` max; `1,752 bytes` free)
- **Upload Verification:** `2,332 bytes` written and read-back verified via `avrdude` (`ATmega328P`, signature `1E 95 0F`)

### Observed Live Serial Output (`9600` baud)
```text
[ 1.69s] Traffic Light Controller Ready
[ 1.74s] State: RED
[ 4.66s] State: RED + YELLOW
[ 5.66s] State: GREEN
[ 8.66s] State: GREEN BLINK
[11.66s] State: YELLOW
[13.16s] State: RED
[16.20s] State: RED + YELLOW
```
The elapsed deltas confirm accurate hardware execution: `RED` (~`2.92–3.0s`), `RED + YELLOW` (`1.00s`), `GREEN` (`3.00s`), `GREEN BLINK` (`3.00s`), `YELLOW` (`1.50s`), looping cleanly back to `RED` with zero dark gap.
