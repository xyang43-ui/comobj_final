# Kinetic Strip: Organic Growth & Interactive Installation

## Overview
**Kinetic Strip** is an interactive light installation designed to explore the intersection of collective ambient behavior and localized human intervention. It consists of six LED-illuminated pillars that simulate organic growth patterns through Perlin noise and respond dynamically to proximity.

The project features a "cross-influence" system where interactions with one pillar ripple through the entire structure, creating a sense of a living, interconnected organism.

## Core Concept
- **Collective Ambient State:** In its default state, the pillars display a synchronized, breathing light pattern driven by organic noise.
- **Localized Intervention:** Individual pillars react to human presence (proximity). When a user approaches, the pillar's "energy" increases, causing it to glow brighter and shift in color.
- **Organic Ripple:** Energy is not contained to a single pillar; it flows to adjacent neighbors, simulating natural diffusion and connectivity.

## Hardware Components
- **Microcontroller:** Arduino-compatible (e.g., Nano ESP32 or similar).
- **Lighting:** 6x WS2812B LED Strips (one per pillar).
- **Sensors:** 4x APDS9960 Proximity & Gesture sensors.
- **Multiplexer:** TCA9548A I2C Multiplexer (to manage multiple sensors on the same I2C bus).

## Media
### Initial Draft / Prototype
[![Initial Draft](https://img.youtube.com/vi/jWCdY7Ppd9E/0.jpg)](https://youtu.be/jWCdY7Ppd9E)
*Early concept and mechanical test.*

### Final Output
[![Final Output](https://img.youtube.com/vi/aby5pLqjmVM/0.jpg)](https://youtu.be/aby5pLqjmVM)
*The completed installation in action.*

## Software
The firmware is written in C++ using the Arduino framework, utilizing the following libraries:
- **FastLED:** For high-performance LED animation and Perlin noise generation.
- **Adafruit_APDS9960:** For proximity sensing.
- **Wire:** For I2C communication via the multiplexer.

The main logic implements an energy-based decay system where proximity readings inject "energy" into pillars, which then decays over time, returning the system to its ambient state.
