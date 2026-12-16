# Project Explanation — Arduino Traffic Light Controller

## Overview
This project implements a **5-phase Traffic Light Controller** on an **Arduino Uno (`ATmega328P`)** driving Red (`D8`), Yellow (`D10`), and Green (`D12`) LEDs, paired with an interactive browser-based simulator and Web Serial telemetry dashboard (`dashboard/index.html`).

---

## Bugs Fixed From the Initial Draft
The original prototype sketch compiled, but had four practical timing and maintainability issues that were fixed in [`traffic_light/traffic_light.ino`](../traffic_light/traffic_light.ino):

1. **Eliminated the 1-Second All-Dark Gap:**
   - *Before:* `digitalWrite(12, LOW); delay(1000);` turned all LEDs completely off for 1 full second before `loop()` restarted at Red.
   - *After:* Green transitions immediately into a 1.5-second Yellow warning phase, and Yellow transitions straight back to Red with zero dark interval.
2. **Added Missing Yellow Warning Phase After Green:**
   - *Before:* Yellow only illuminated alongside Red before Green (`Red + Yellow`), never after Green before switching back to Red.
   - *After:* Added a dedicated **1.5 s Yellow** phase after the 3 Green blinks so drivers get a clear stop warning.
3. **Guaranteed Clean Startup Pin States:**
   - *After:* `setup()` explicitly writes `LOW` to `RED_PIN`, `YELLOW_PIN`, and `GREEN_PIN` right after `pinMode(..., OUTPUT)` and initializes `Serial.begin(9600)`.
4. **Replaced Hardcoded Numbers & Duplicated Blink Code:**
   - *After:* Uses `const uint8_t` pin constants (`RED_PIN = 8`, `YELLOW_PIN = 10`, `GREEN_PIN = 12`) and a `for (int i = 0; i < 3; i++)` loop for the 3 green warning blinks.

---

## Folder & File Breakdown

| Path | Role |
| :--- | :--- |
| [`traffic_light/traffic_light.ino`](../traffic_light/traffic_light.ino) | Verified Arduino Uno C++ firmware with `9600` baud state telemetry |
| [`dashboard/index.html`](../dashboard/index.html) | Interactive simulator & live USB Web Serial telemetry UI |
| [`dashboard/style.css`](../dashboard/style.css) | Responsive dark-mode styling for the signal head and telemetry cards |
| [`dashboard/app.js`](../dashboard/app.js) | Exact 11.5-second phase engine (`RED` → `RED+YELLOW` → `GREEN` → `GREEN BLINK` → `YELLOW`) & Web Serial parser |
| [`docs/HARDWARE_WIRING_GUIDE.md`](HARDWARE_WIRING_GUIDE.md) | Pinout table, `220 Ω–330 Ω` resistor calculations, and module compatibility notes |
| [`docs/ARCHITECTURE_AND_TIMING.md`](ARCHITECTURE_AND_TIMING.md) | State transitions, timing table, memory usage, and serial verification log |
| [`docs/images/`](images/) | Rendered dashboard preview, wiring diagram, and timing waveform PNGs |

---

## How the Dashboard Website Works
- **Offline Simulation Mode:** Open `dashboard/index.html` in any modern browser to watch the exact 11.5-second cycle live, inspect digital pin `HIGH`/`LOW` states, pause/resume, or step manually through phases.
- **Live Arduino USB Mode:** Click **Connect Arduino (USB)** in Chrome or Edge (served over `localhost` or `https`) to stream live `State: ...` lines directly from the Arduino Uno at `9600` baud using the Web Serial API.
