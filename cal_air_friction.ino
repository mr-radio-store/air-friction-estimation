/*

Calculate air friction based on rpm: Simulation

***
Fd​=21​ρCd​Av2
Where:
    FdFd​ = drag force (N)
    ρρ = air density (kg/m³), ~1.225 at sea level, 15°C
    CdCd​ = drag coefficient (dimensionless), depends on shape (approximate value)
    AA = frontal area of the fan blade swept by the air (m²)
    vv = wind speed (m/s)
***

Wire connection
1. OLED Display (I2C) – SSD1306
OLED Pin	Arduino Pin
VCC	5V
GND	GND
SDA	A4 (UNO) / 20 (Mega)
SCL	A5 (UNO) / 21 (Mega)
2. ACS712 Current Sensor
ACS712 Pin	Arduino Pin
VCC	5V
GND	GND
OUT	A1
3. OLED wire connecction
 Wiring: I2C OLED
OLED Pin	Arduino Uno / Mega
VCC	5V
GND	GND
SDA	A4 (Uno) / 20 (Mega)
SCL	A5 (Uno) / 21 (Mega)

*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1  // No reset pin used

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Physical constants
const float AIR_DENSITY = 1.225;
const float DRAG_COEFFICIENT = 1.0;
const float FAN_DIAMETER_M = 0.1;
const float FAN_RADIUS = FAN_DIAMETER_M / 2.0;
const float SWEPT_AREA = 3.1416 * FAN_RADIUS * FAN_RADIUS;

unsigned long lastMeasurementTime = 0;

// Simulated variables
float rpm = 0.0;
float windSpeed = 0.0;
float dragForce = 0.0;

void setup() {
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed!");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.display();

  lastMeasurementTime = millis();
  randomSeed(analogRead(A0));
}

void loop() {
  unsigned long currentTime = millis();

  if (currentTime - lastMeasurementTime >= 500) {
    lastMeasurementTime = currentTime;

    // Simulate RPM
    rpm = random(0, 3001);

    // Compute values
    windSpeed = 3.1416 * FAN_DIAMETER_M * (rpm / 60.0);
    dragForce = 0.5 * AIR_DENSITY * DRAG_COEFFICIENT * SWEPT_AREA * windSpeed * windSpeed;

    // Debug output
    Serial.print("WS: "); Serial.print(windSpeed, 2);
    Serial.print(" m/s, DF: "); Serial.print(dragForce, 4);
    Serial.println(" N");

    // Update status bars
    drawStatusBars(windSpeed, dragForce);
  }
}

void drawStatusBars(float wind, float drag) {
  display.clearDisplay();

  // Wind speed label and value
  display.setCursor(0, 0);
  display.print("Wind: ");
  display.print(wind, 2);
  display.print(" m/s");

  // Wind bar
  int windBarLength = map(constrain(wind * 10, 0, 100), 0, 100, 0, SCREEN_WIDTH - 2);
  display.drawRect(0, 12, SCREEN_WIDTH - 1, 10, SSD1306_WHITE);
  display.fillRect(1, 13, windBarLength, 8, SSD1306_WHITE);

  // Drag force label and value
  display.setCursor(0, 32);
  display.print("Drag: ");
  display.print(drag, 4);
  display.print(" N");

  // Drag bar
  int dragBarLength = map(constrain(drag * 100, 0, 100), 0, 100, 0, SCREEN_WIDTH - 2);
  display.drawRect(0, 44, SCREEN_WIDTH - 1, 10, SSD1306_WHITE);
  display.fillRect(1, 45, dragBarLength, 8, SSD1306_WHITE);

  display.display();
}
