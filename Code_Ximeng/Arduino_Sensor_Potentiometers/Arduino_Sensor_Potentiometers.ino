#include <Adafruit_NeoPixel.h>

// GSR (Galvanic Skin Response)
#define GSR A0                   
int sensorValue = 0;
int gsr_average = 0;

// Thermistor
#define ThermistorPin A1         
float R1 = 10000;                // Resistance value
float logR2, R2, T, Tc;         
float c1 = 1.009249522e-03, c2 = 2.378405444e-04, c3 = 2.019202697e-07;  

// Neopixel
#define PIN 6                    
#define NUMPIXELS 28             // Number of LEDs in the strip
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

// Potentiometers
#define POT1 A2                  // First potentiometer pin
#define POT2 A3                  // Second potentiometer pin
#define POT3 A4                  // Third potentiometer pin

// Variables for color
int currentRed = 0;
int currentGreen = 0;
int currentBlue = 255;           // Initial color is blue
int targetRed, targetGreen = 0, targetBlue;

// Timer
unsigned long previousMillis = 0;   // Stores the last update time
const long interval = 100;          // Time interval in milliseconds

void setup() {
  Serial.begin(9600);
  pixels.begin();                // Initialize the Neopixel strip
}

void loop() {
  unsigned long currentMillis = millis();

  // Check if it's time to update
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;  

    // Read GSR sensor data and calculate the average
    long sum = 0;
    for (int i = 0; i < 10; i++) { 
      sensorValue = analogRead(GSR);
      sum += sensorValue;
      delay(5);
    }
    gsr_average = sum / 10;

    // Read temperature data from the thermistor
    int Vo = analogRead(ThermistorPin);
    R2 = R1 * (1023.0 / (float)Vo - 1.0);
    logR2 = log(R2);
    T = (1.0 / (c1 + c2 * logR2 + c3 * logR2 * logR2 * logR2));
    Tc = T - 273.15;

    // Read potentiometer values
    int pot1Value = analogRead(POT1); // Value from the first potentiometer
    int pot2Value = analogRead(POT2); // Value from the second potentiometer
    int pot3Value = analogRead(POT3); // Value from the third potentiometer

    // Map the temperature to a color range, adjusting the scale with potentiometer 3
    float mappingScale = map(pot3Value, 0, 1023, 1, 10) / 10.0; // Adjust scaling factor
    int colorValue = map(Tc, 20, 27, 0, 255 * mappingScale); 
    colorValue = constrain(colorValue, 0, 255);

    // Set target colors: Red increases, Blue decreases, creating a transition from blue to red
    targetRed = colorValue;            
    targetBlue = 255 - colorValue;

    // Smooth transition effect
    currentRed += (targetRed - currentRed) * 0.1;   // Adjust transition speed
    currentGreen += (targetGreen - currentGreen) * 0.1;
    currentBlue += (targetBlue - currentBlue) * 0.1;

    // Set the color for all pixels
    for (int i = 0; i < NUMPIXELS; i++) {
      pixels.setPixelColor(i, pixels.Color(currentRed, currentGreen, currentBlue));
    }

    pixels.show(); // Update the LED strip

    // Send time, GSR, temperature, and potentiometer data to the serial monitor
    Serial.print(currentMillis / 1000.0, 2);  // Output time in seconds, with 2 decimal places
    Serial.print(" ");                        // Space separator
    Serial.print(gsr_average);               // Output GSR data
    Serial.print(" ");                        // Space separator
    Serial.print(Tc);                         // Output temperature data
    Serial.print(" ");                        // Space separator
    Serial.print(pot1Value);                 // Output value from the first potentiometer
    Serial.print(" ");                        // Space separator
    Serial.print(pot2Value);                 // Output value from the second potentiometer
    Serial.print(" ");                        // Space separator
    Serial.println(pot3Value);               // Output value from the third potentiometer
  }
}


