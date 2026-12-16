# Arduino Traffic Light Controller

![Arduino Uno](https://img.shields.io/badge/Board-Arduino%20Uno%20(ATmega328P)-00979D?logo=arduino&logoColor=white)
![Serial](https://img.shields.io/badge/Telemetry-9600%20Baud%20Serial-3b82f6)
![Dashboard](https://img.shields.io/badge/Dashboard-Web%20Simulator%20%2B%20Web%20Serial-22d37a)
![Status](https://img.shields.io/badge/Verification-Compiled%20%26%20Hardware%20Tested-success)

A clean, verified **5-phase Traffic Light Controller** for **Arduino Uno / Nano / Mega**, paired with an **interactive browser-based Simulator & Web Serial Telemetry Dashboard** (`dashboard/index.html`) and complete hardware documentation.

---

## Dashboard & Live Telemetry Preview

![Arduino Traffic Light Dashboard Preview](docs/images/dashboard-preview.png)

> The dashboard mirrors the exact `11.5 s` microcontroller state machine in real time offline, or connects directly to your Arduino Uno via USB (`9600` baud) using the **Web Serial API** in Chrome / Edge.

---

## Why This Version Fixes Common Prototype Bugs
- **Zero all-dark transition gaps:** Green transitions directly into a `1.5 s` Yellow warning, then straight to Red.
- **Full warning sequence:** Includes a dedicated `YELLOW` phase after `GREEN BLINK (3×)` before returning to `RED`.
- **Clean startup state:** Explicitly forces `RED`, `YELLOW`, and `GREEN` pins `LOW` in `setup()` before entering `loop()`.
- **Maintainable firmware:** Named `const uint8_t` pin constants, `for`-loop blink logic, and structured `9600` baud `State: ...` serial logs.

---

## 5-Phase Timing Sequence (`11.5 s` Cycle)

| Phase | Signal State | `D8` (Red) | `D10` (Yellow) | `D12` (Green) | Duration |
| :---: | :--- | :---: | :---: | :---: | :---: |
| **1** | `State: RED` | `HIGH` | `LOW` | `LOW` | `3.0 s` |
| **2** | `State: RED + YELLOW` | `HIGH` | `HIGH` | `LOW` | `1.0 s` |
| **3** | `State: GREEN` | `LOW` | `LOW` | `HIGH` | `3.0 s` |
| **4** | `State: GREEN BLINK` | `LOW` | `LOW` | `3 × (0.5 s OFF / 0.5 s ON)` | `3.0 s` |
| **5** | `State: YELLOW` | `LOW` | `HIGH` | `LOW` | `1.5 s` |

```mermaid
stateDiagram-v2
    [*] --> RED
    RED --> RED_YELLOW : 3.0 s
    RED_YELLOW --> GREEN : 1.0 s
    GREEN --> GREEN_BLINK : 3.0 s
    GREEN_BLINK --> YELLOW : 3x 500ms blink (3.0 s)
    YELLOW --> RED : 1.5 s (zero dark gap)
```

![Signal Timing Waveform Diagram](docs/images/timing-diagram.png)

---

## Hardware Wiring & Connections

| Signal | Arduino Pin | Connection Path |
| :--- | :--- | :--- |
| **Red LED** | Digital `D8` | `D8` → `220 Ω–330 Ω Resistor` → Red LED Anode (`+`) → Cathode (`-`) → `GND` |
| **Yellow LED** | Digital `D10` | `D10` → `220 Ω–330 Ω Resistor` → Yellow LED Anode (`+`) → Cathode (`-`) → `GND` |
| **Green LED** | Digital `D12` | `D12` → `220 Ω–330 Ω Resistor` → Green LED Anode (`+`) → Cathode (`-`) → `GND` |
| **Common Ground** | `GND` | Shared ground rail connecting all 3 LED cathodes to Arduino `GND` |

![Hardware Wiring Schematic](docs/images/wiring-diagram.png)

> Always place one `220 Ω–330 Ω` current-limiting resistor in series with each discrete LED (~`13 mA` per pin). Pre-built 3-LED traffic light modules usually have SMD resistors onboard.

---

## Verified Build & Hardware Test Output

- **Board Target:** `arduino:avr:uno` (`ATmega328P`, signature `1E 95 0F`)
- **Flash Usage:** `2,332 bytes` (`7%` of `32,256 bytes`) · **SRAM:** `296 bytes` (`14%` of `2,048 bytes`)
- **Upload Verification:** Flash read-back verified (`2,332 bytes` matched)
- **Live Serial Monitor (`9600` baud):**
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

---

## Quick Start

### 1. Upload Firmware to Arduino Uno
Open [`traffic_light/traffic_light.ino`](traffic_light/traffic_light.ino) in **Arduino IDE**, select **Arduino Uno** and your COM port, and click **Upload**—or use `arduino-cli`:
```bash
arduino-cli compile --fqbn arduino:avr:uno traffic_light
arduino-cli upload -p <YOUR_PORT> --fqbn arduino:avr:uno --verify traffic_light
```

### 2. Launch the Simulator & Telemetry Dashboard
Open [`dashboard/index.html`](dashboard/index.html) in a browser (or serve locally with Python for Web Serial USB support):
```bash
python -m http.server 8000 --directory dashboard
```
Then visit `http://localhost:8000` and optionally click **Connect Arduino (USB)** in Chrome or Edge.

---

## Repository Structure & Documentation

```text
├── .gitignore
├── README.md
├── traffic_light/
│   └── traffic_light.ino              # Verified Arduino Uno C++ sketch
├── dashboard/
│   ├── index.html                     # Live traffic simulator & Web Serial UI
│   ├── style.css                      # Responsive dark-mode dashboard styles
│   └── app.js                         # 11.5s cycle state engine & Serial parser
└── docs/
    ├── PROJECT_EXPLANATION.md         # Design rationale & bug-fix walkthrough
    ├── HARDWARE_WIRING_GUIDE.md       # Breadboard wiring, Ohm's law & module notes
    ├── ARCHITECTURE_AND_TIMING.md     # Cycle schedule, memory & telemetry specs
    └── images/
        ├── dashboard-preview.png      # Live simulator dashboard screenshot
        ├── wiring-diagram.png         # Pin D8/D10/D12 wiring schematic
        └── timing-diagram.png         # 11.5s waveform & phase diagram
```

- [Project Explanation](docs/PROJECT_EXPLANATION.md)
- [Hardware Wiring Guide](docs/HARDWARE_WIRING_GUIDE.md)
- [Architecture & Timing Spec](docs/ARCHITECTURE_AND_TIMING.md)
