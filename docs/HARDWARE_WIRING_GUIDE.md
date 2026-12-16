# Hardware Wiring & Connection Guide

## Bill of Materials
- 1 × **Arduino Uno / Nano / Mega** (`ATmega328P` or compatible)
- 1 × **Red LED**, 1 × **Yellow LED**, 1 × **Green LED** *(or a 3-LED Traffic Light Module)*
- 3 × **220 Ω – 330 Ω** current-limiting resistors *(1 per LED; skip if your pre-built module has SMD resistors onboard)*
- Breadboard + jumper wires + USB programming cable

---

## Pin-by-Pin Wiring Table

| Signal | Arduino Pin | Circuit Path |
| :--- | :--- | :--- |
| **Red LED** | Digital `D8` | `D8` → `220 Ω–330 Ω Resistor` → Red LED **Anode (`+`, longer leg)** → **Cathode (`-`, shorter leg / flat side)** → `GND` |
| **Yellow LED** | Digital `D10` | `D10` → `220 Ω–330 Ω Resistor` → Yellow LED **Anode (`+`, longer leg)** → **Cathode (`-`, shorter leg / flat side)** → `GND` |
| **Green LED** | Digital `D12` | `D12` → `220 Ω–330 Ω Resistor` → Green LED **Anode (`+`, longer leg)** → **Cathode (`-`, shorter leg / flat side)** → `GND` |
| **Ground** | `GND` | Shared ground rail tying all 3 LED cathodes to an Arduino `GND` pin |

![Arduino Traffic Light Wiring Diagram](images/wiring-diagram.png)

---

## Resistor Calculation (Why `220 Ω – 330 Ω` Is Required)
An Arduino Uno digital pin outputs **`5.0 V`** when `HIGH` and is safely rated for ~`20 mA` continuous current (`40 mA` absolute max). Without a series resistor, an LED acts nearly like a short circuit and can burn out both the LED and the microcontroller pin.

Using Ohm's Law (`R = (V_supply - V_LED) / I_target`):
- **Red / Yellow LED** (`V_LED ≈ 2.0 V`) with `220 Ω`: `(5.0 - 2.0) / 220 ≈ 13.6 mA`
- **Green LED** (`V_LED ≈ 2.2 V – 3.0 V`) with `220 Ω`: `(5.0 - 2.2) / 220 ≈ 12.7 mA`
- Using **`330 Ω`** yields ~`6–9 mA`, which is still bright indoors and ultra-safe for all pins simultaneously.

---

## Pre-Built 3-LED Traffic Light Module Note
If you use a ready-made 4-pin traffic light PCB (`R`, `Y`, `G`, `GND`):
1. Check whether SMD resistors (`221` / `331`) are already soldered on the board—if yes, external resistors are not needed.
2. Connect `R → D8`, `Y → D10`, `G → D12`, and `GND → GND`.
3. Double-check the module silkscreen: some modules order pins as `G-Y-R` or use common-anode (`VCC` instead of `GND`, requiring inverted `LOW`/`HIGH` logic).

## SPI Pin Notice (`D10` & `D12`)
On Arduino Uno/Nano, `D10` (`SS`) and `D12` (`MISO`) are also part of the hardware SPI bus. They work completely fine for standalone LEDs; only reassign them if you later attach an SPI shield or SD card module.
