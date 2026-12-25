# RURALSAFE – Smart Speed Detection & Curve Warning System

> **Theme:** Safer Speeds on Rural Roads and Highways  
> **Team:** CLONES (Nadimpalli Satyanarayana Raju Institute of Technology (NSRIT), Visakhapatnam, India)

## 1. Theme and Problem
* **Theme:** Safer Speeds on Rural Roads and Highways.
* **Problem Definition:** On rural highways, drivers frequently enter sharp curves and blind bends faster than road geometry safely allows. Static warning signs are often missed, ignored, or poorly visible at night, especially in rural stretches lacking power infrastructure or active speed enforcement. According to the challenge brief statistics, **70.8% of road deaths occurred in rural areas** and **~70% of crashes are linked to over-speeding**.

## 2. Solution Overview
**RURALSAFE** is a standalone, solar-powered roadside warning system that turns a passive curve sign into an active, speed-aware warning point.
* **What it does:** Detects an approaching vehicle's speed using a non-contact Doppler radar, compares it against the road authority's approved advisory speed, and triggers a high-visibility LED speed readout (`SLOW DOWN`) alongside a flashing amber beacon if overspeeding.
* **Who uses it:** Four-wheeler drivers, two-wheeler riders, and pedestrians near rural highway bends (beneficiaries); highway/road authorities, traffic police, and road-safety engineers (deployers).

## 3. How It Works (Architecture & Control Logic)
Operates in a real-time **Sense -> Filter -> Decide -> Warn** loop without mobile internet or driver apps:
1. **Sense:** 24 GHz Doppler radar measures approaching vehicle speed within a defined detection zone.
2. **Filter:** ESP32 microcontroller validates the radar signal, applies a 3-sample median stability filter, and rejects implausible spikes (< 5 km/h or > 180 km/h).
3. **Decide & Warn:**
   * **Normal (`Speed <= Advisory Threshold`):** LED display shows speed + `"SAFE SPEED"`; Amber beacon `OFF`.
   * **Overspeed (`Speed > Advisory Threshold`):** LED display flashes speed + `"SLOW DOWN"`; Amber beacon flashes at 2 Hz.
   * **Fail-Safe (`Invalid / Missing Radar`):** Displays `"CAUTION: SHARP CURVE"` and logs a maintenance flag—never displaying a guessed speed.
4. **Power Subsystem:** 20W Solar Panel + Charge Controller + 12V Battery with night-time LED dimming.

## 4. Setup and Run
* **Software Simulation:** Run `python3 simulation_and_logs/simulate_radar_test.py` to generate `sample_serial_log.csv`.
* **Hardware Firmware:** Open `firmware/ruralsafe_controller.ino` in Arduino IDE / `arduino-cli`, select **ESP32 Dev Module**, wire per `hardware/wiring_diagram.txt`, and flash.

## 5. Data & Components List (Indicative Prototype BOM)

| Component | Specification | Est. Cost (INR) |
| :--- | :--- | :--- |
| Microcontroller | ESP32 DevKit V1 (Dual-Core, Low-Power) | Rs. 500 - 900 |
| Speed Sensor | 24 GHz Doppler Radar Speed Module (UART/Analog) | Rs. 1,500 - 4,000 |
| Visual Warning | High-Brightness Outdoor LED Display + 12V Amber Beacon | Rs. 1,200 - 2,500 |
| Solar Power Kit | 20W Solar Panel + Charge Controller + 12V/7Ah Battery | Rs. 2,000 - 3,500 |
| Mechanics | IP65 Weatherproof Enclosure, Mounting Pole & Wiring | Rs. 1,000 - 2,000 |
| **Total Estimated Prototype Cost** | *(Excludes civil works & large-scale deployment)* | **Rs. 6,200 - 12,900** |

## 6. Results, Current Stage & Limitations
* **Current Stage:** Concept design, control-loop firmware, and simulation validation (no field-tested crash reduction is claimed prior to pilot trials).
* **Planned Validation Metrics:** Median and 95th-percentile speed error vs. reference radar; overspeed flag accuracy; false alerts/hour across day, night, and rain; pre/post 85th-percentile approach speed.
* **Limitations:** Cosine-angle alignment sensitivity, multi-vehicle occlusion in dense traffic, heavy rain attenuation, and reliance on voluntary driver compliance.

## 7. Demo and Pitch Links
* **Demo Video (<= 2 Mins):** `https://drive.google.com/file/d/1vtr_peVAevpoq61Mg0ZWQC7Cimnax-YE/view?usp=drive_link`
* **Pitch Deck (10 Slides):** `https://docs.google.com/presentation/d/1OdRfXEWzVQMI5_yGjZ4P1u2ASwd5nokZ/edit?usp=drive_link&ouid=100143600944916803390&rtpof=true&sd=true `

## 8. Team Contributions
* **Jyoshna Karri** – *Embedded & Sensor Lead:* Doppler radar interfacing, speed filtering algorithm, ESP32 firmware, and bench testing.
* **Dunga Geetha** – *Power & Hardware Lead:* Solar power sizing, battery management, outdoor LED display/beacon integration, and IP65 enclosure design.
* **Bodala Raga Sindhuja** – *Validation & Pitch Lead:* Test plan design, anonymized data logging, road-safety audit research, and pitch documentation.
