# Automated-Irrigation-Controller-Actuator-Logic-
ESP32 automated irrigation system demonstrating 12-bit ADC oversampling, EMA signal filtering, electronic relay switching, and closed-loop hysteresis control.

## Description
This project implements a closed-loop Automated Irrigation Controller simulated on an ESP32 DevKit in Wokwi. An analog potentiometer emulates a soil moisture sensor connected to ESP32's 12-bit ADC (`GPIO34`), where raw analog readings (`0–4095`) are stabilized using 16-sample oversampling and an Exponential Moving Average (EMA) low-pass filter ($\alpha = 0.25$) before being calibrated and mapped to a `0–100%` moisture scale. To drive a water pump safely without rapid relay chatter near threshold boundaries, the firmware uses a closed-loop hysteresis state machine—activating the relay (`GPIO26`) when moisture drops below `30%`, deactivating it once moisture rises above `45%`, and holding the existing state across the `30%–45%` deadband—paired with glitch-free boot initialization and configurable Active-LOW/Active-HIGH relay polarity.

This prototype demonstrates three core embedded engineering skills:
- **Analog-to-Digital Conversion (ADC):** Reads 12-bit analog signals on `GPIO34`, reduces noise through 16-sample oversampling and EMA filtering, and constrains mapped moisture readings between `0%` and `100%`.
- **Electronic Relay Mechanics:** Drives a relay module on `GPIO26` with safe pre-`OUTPUT` boot state enforcement to prevent accidental startup activation, alongside configurable `RELAY_ACTIVE_LOW` trigger polarity.
- **Closed-Loop Threshold Logic:** Continuously evaluates moisture feedback against `< 30%` (ON) and `> 45%` (OFF) thresholds with a `30%–45%` hysteresis deadband for stable pump actuation.

## How to run
1. Open **Wokwi** and create or load the ESP32 project containing `sketch.ino` and `diagram.json`.
2. Click the **Play (`▶`)** button to start the simulation and open the **Serial Monitor** at `115200` baud.
3. Drag the potentiometer knob toward the dry/low-moisture end (`< 30%`) to turn the pump **ON**, and toward the wet/high-moisture end (`> 45%`) to turn the pump **OFF**.
