#include <Adafruit_NeoPixel.h>

// --- PIN DEFINITIONS ---
#define PIN_NEOPIXEL 3
#define NUMPIXELS 20

#define PIN_WEATHER A4
#define PIN_POT A5
#define PIN_TOP A2
#define PIN_BOT A3

#define PIN_LED_TOP 7
#define PIN_LED_BOT 8

// Initialize the NeoPixel strip
Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUMPIXELS, PIN_NEOPIXEL, NEO_GRB + NEO_KHZ800);

void setup() {
  // Start the Serial Monitor so you can read your resistor values for calibration
  Serial.begin(9600);
  
  // Initialize outputs
  strip.begin();
  strip.show(); // Initialize all pixels to 'off'
  
  pinMode(PIN_LED_TOP, OUTPUT);
  pinMode(PIN_LED_BOT, OUTPUT);
  
  // Analog pins are inputs by default, so no need for pinMode() for A2-A5
}

void loop() {
  // 1. READ ALL SENSORS
  // ---------------------------------------------------------
  int tempValue = analogRead(PIN_POT);       // Reads 0 to 1023
  int weatherValue = analogRead(PIN_WEATHER); // Reads 0 to 1023
  int topValue = analogRead(PIN_TOP);         // Reads 0 to 1023
  int botValue = analogRead(PIN_BOT);         // Reads 0 to 1023

  // Print values to the Serial Monitor for calibration
  // (Use this to figure out what numbers your resistors actually output!)
  Serial.print("Temp: "); Serial.print(tempValue);
  Serial.print(" | Weather: "); Serial.print(weatherValue);
  Serial.print(" | Top: "); Serial.print(topValue);
  Serial.print(" | Bot: "); Serial.println(botValue);

  // 2. THERMOMETER DISPLAY (NEOPIXEL)
  // ---------------------------------------------------------
  int ledsToLight = map(tempValue, 0, 1023, 0, NUMPIXELS);
  
  strip.clear(); // Turn off all pixels first
  
  // Fill the strip up to the current 'ledsToLight'
  for(int i = 0; i < ledsToLight; i++) {
    
    // Zone 1: First 5 LEDs are Blue (Pixels 0 to 4)
    if (i < 6) {
      strip.setPixelColor(i, strip.Color(0, 0, 64)); 
    }
    // Zone 2: Middle 6 LEDs are Yellow (Pixels 5 to 10)
    else if (i < 13) {
      strip.setPixelColor(i, strip.Color(64, 64, 0)); 
    }
    // Zone 3: Last 5 LEDs are Red (Pixels 11 to 15)
    else {
      strip.setPixelColor(i, strip.Color(64, 0, 0)); 
    }
    
  }
  
  strip.show(); // Send the updated colors to the strip


// 3. GAME LOGIC & WIN CONDITION
  // ---------------------------------------------------------
  bool topCorrect = false;
  bool botCorrect = false;


  // SCENARIO 1: SNOW
  // Weather token is Snow (100k) AND Temp dial is turned down to the BLUE zone (< 320)
  if (weatherValue > 5 && weatherValue < 350 && tempValue < 350) {
    
    // Player needs Winter Top (100k) and Winter Bottoms/Boots (100k)
    if (topValue > 5 && topValue < 350) {
      topCorrect = true;
    }
    if (botValue > 5 && botValue < 350) {
      botCorrect = true;
    }
  }
  
  // SCENARIO 2: RAIN
  // Weather token is Rain (10k) AND Temp dial is in the moderate YELLOW zone (320 to 700)
  else if (weatherValue > 350 && weatherValue < 650 && tempValue >= 350 && tempValue) {
    
    // Player needs Rain-clothes Top (10k) and Rain-clothes Bottoms (10k)
    if (topValue > 350 && topValue < 650) {
      topCorrect = true;
    }
    if (botValue > 350 && botValue < 650) {
      botCorrect = true;
    }
  }
  
  // SCENARIO 3: SUNNY / CLEAR SKIES
  // Weather token is Sunny (1k) AND Temp dial is turned up to the RED zone (> 700)
  else if (weatherValue > 650 && tempValue > 700) {
    
    // Player needs Summer Top (1k) and Summer Bottoms (1k)
    if (topValue > 650) {
      topCorrect = true;
    }
    if (botValue > 650) {
      botCorrect = true;
    }
  }

  // 4. TRIGGER WIN LEDS
  // ---------------------------------------------------------
  if (topCorrect) {
    digitalWrite(PIN_LED_TOP, HIGH);
  } else {
    digitalWrite(PIN_LED_TOP, LOW);
  }

  if (botCorrect) {
    digitalWrite(PIN_LED_BOT, HIGH);
  } else {
    digitalWrite(PIN_LED_BOT, LOW);
  }

  // Small delay to keep the simulation running smoothly
  delay(100); 
}