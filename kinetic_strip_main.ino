#include <Wire.h>
#include <Adafruit_APDS9960.h>
#include <FastLED.h>

/**
 * KINETIC STRIP: ORGANIC GROWTH & CROSS-INFLUENCE FIRMWARE
 * 
 * Layout:
 * [P 0: G5] [P 1: G8] [P 2: G6] [P 3: G7] [P 4: G10] [P 5: G9]
 * Sensors:      S0        S1        S2         S3
 */

#define MUX_ADDR 0x70
#define NUM_SENSORS 4
#define NUM_PILLARS 6
#define LEDS_PER_PILLAR 8

const int pillarPins[NUM_PILLARS] = {5, 8, 6, 7, 10, 9};
const int sensorToPillar[NUM_SENSORS] = {1, 2, 3, 4};

CRGB leds[NUM_PILLARS][LEDS_PER_PILLAR];
Adafruit_APDS9960 apds[NUM_SENSORS];

// Visual State Arrays
float pillarEnergy[NUM_PILLARS];     // Current "excitement" level
uint8_t pillarBaseHue[NUM_PILLARS];  // Shifting base color
uint16_t noiseOffset[NUM_PILLARS];   // Unique noise seed per pillar

void selectChannel(uint8_t channel) {
  if (channel > 7) return;
  Wire.beginTransmission(MUX_ADDR);
  Wire.write(1 << channel);
  Wire.endTransmission();
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  
  // 1. Initialize LEDs
  FastLED.addLeds<WS2812B, 5, GRB>(leds[0], LEDS_PER_PILLAR);
  FastLED.addLeds<WS2812B, 8, GRB>(leds[1], LEDS_PER_PILLAR);
  FastLED.addLeds<WS2812B, 6, GRB>(leds[2], LEDS_PER_PILLAR);
  FastLED.addLeds<WS2812B, 7, GRB>(leds[3], LEDS_PER_PILLAR);
  FastLED.addLeds<WS2812B, 10, GRB>(leds[4], LEDS_PER_PILLAR);
  FastLED.addLeds<WS2812B, 9, GRB>(leds[5], LEDS_PER_PILLAR);
  
  FastLED.setBrightness(180);

  // 2. Initialize Sensors
  for (int i = 0; i < NUM_SENSORS; i++) {
    selectChannel(i);
    if (apds[i].begin()) {
      apds[i].enableProximity(true);
      apds[i].setProxGain(APDS9960_PGAIN_8X);
    }
  }

  // 3. Initialize Organic Seeds
  for (int i = 0; i < NUM_PILLARS; i++) {
    pillarEnergy[i] = 0;
    pillarBaseHue[i] = 160 + random8(40); // Initial Purples/Cyans
    noiseOffset[i] = random16();
  }
}

void loop() {
  // --- A. Proximity & Influence Ripple ---
  float sensorReading[NUM_SENSORS];
  
  for (int i = 0; i < NUM_SENSORS; i++) {
    selectChannel(i);
    uint8_t prox = apds[i].readProximity();
    int pIdx = sensorToPillar[i];
    
    if (prox > 40) {
      // Direct influence
      float force = map(prox, 40, 255, 10, 50) / 100.0;
      pillarEnergy[pIdx] += force;
      
      // Cross-Pillar Influence (Ripple to neighbors)
      if (pIdx > 0) pillarEnergy[pIdx-1] += force * 0.4;
      if (pIdx < NUM_PILLARS-1) pillarEnergy[pIdx+1] += force * 0.4;
      
      // Random shift in hue when touched
      if (random8() < 20) pillarBaseHue[pIdx] += random8(2, 5);
    }
  }

  // --- B. Update & Render Organic Visuals ---
  uint32_t t = millis();

  for (int i = 0; i < NUM_PILLARS; i++) {
    // Energy decay (slowly returns to ambient)
    pillarEnergy[i] *= 0.92;
    pillarEnergy[i] = constrain(pillarEnergy[i], 0.0, 1.5);

    // Slowly shift base hue for natural variety
    if (t % 100 == 0) pillarBaseHue[i]++; 

    // Per-pillar noise for "growth" movement
    noiseOffset[i] += 5; // Speed of organic movement

    for (int l = 0; l < LEDS_PER_PILLAR; l++) {
      // Calculate individual LED brightness using Perlin noise
      // This creates a "flowing" or "glowing" effect rather than solid blocks
      uint8_t noiseVal = inoise8(noiseOffset[i], l * 100, t / 4);
      
      // Determine Hue: Shifts between base color and interaction color (Cyan)
      uint8_t hue = pillarBaseHue[i] + (pillarEnergy[i] * 20);
      
      // Determine Saturation: Interactive bursts are less saturated (whiter/brighter)
      uint8_t sat = 255 - (pillarEnergy[i] * 100);
      sat = constrain(sat, 150, 255);

      // Determine Brightness: Base ambient noise + Energy pulse
      uint8_t brite = qadd8(map(noiseVal, 0, 255, 20, 80), pillarEnergy[i] * 150);

      // Avoid heavy reds by constraining hue (range 140-250 covers Blue->Cyan->Purple)
      hue = constrain(hue, 140, 255); 

      leds[i][l] = CHSV(hue, sat, brite);
    }
    
    // Smoothly blend the entire strip to avoid jitter
    // (FastLED handles the internal buffer, we just update it)
  }

  FastLED.show();
  delay(10);
}


