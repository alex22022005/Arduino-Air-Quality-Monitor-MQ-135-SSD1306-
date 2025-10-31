#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET     -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define MQ135_PIN A0
#define BUZZER_PIN 7

// Constants for calibration
#define RL_VALUE                     10.0    // Load resistance in kilo ohms
#define RO_CLEAN_AIR_FACTOR           3.6     // Sensor resistance in clean air

float Ro = 10.0; // Will be set after calibration

void setup() {
  Serial.begin(9600);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  display.clearDisplay();

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, HIGH); // Buzzer OFF initially

  loadingAnimation(); // Show loading animation

  Ro = calibrateSensor(); // Calibrate MQ135
}

void loop() {
  float sensor_volt = analogRead(MQ135_PIN) * (5.0 / 1023.0);
  float RS_air = ((5.0 * RL_VALUE) / sensor_volt) - RL_VALUE;
  float ratio = RS_air / Ro;

  float CO_ppm = pow(10, (log10(ratio) - 0.64) / -0.36); // Carbon Monoxide
  float NH3_ppm = pow(10, (log10(ratio) - 0.48) / -0.44); // Ammonia
  float NO2_ppm = pow(10, (log10(ratio) - 1.10) / -0.36); // Nitrogen Dioxide

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(0, 0);
  display.println("Gas Readings:");

  display.setCursor(0, 16);
  display.print("CO : ");
  display.print(CO_ppm, 1);
  display.println(" ppm");

  display.setCursor(0, 32);
  display.print("NH3: ");
  display.print(NH3_ppm, 1);
  display.println(" ppm");

  display.setCursor(0, 48);
  display.print("NO2: ");
  display.print(NO2_ppm, 1);
  display.println(" ppm");

  display.display();

  // Set safe threshold values (adjust as needed)
  float CO_threshold = 20.0;   // Carbon Monoxide safe limit (example)
  float NH3_threshold = 25.0;  // Ammonia safe limit (example)
  float NO2_threshold = 1.0;   // Nitrogen Dioxide safe limit (example)

  // Check and control buzzer
  if (CO_ppm > CO_threshold || NH3_ppm > NH3_threshold || NO2_ppm > NO2_threshold) {
    digitalWrite(BUZZER_PIN, HIGH); // Buzzer ON
  } else {
    digitalWrite(BUZZER_PIN, LOW);  // Buzzer OFF
  }

  delay(2000); // Update every 2 seconds
}

// -----------------------
// FUNCTION: CALIBRATION
// -----------------------
float calibrateSensor() {
  display.clearDisplay();
  display.setTextSize(1.5);
  display.setCursor(0, 0);
  display.println("Calibrating");
  display.display();

  float val = 0.0;
  int totalSamples = 50;

  for (int i = 0; i < totalSamples; i++) {
    val += calculateResistance(analogRead(MQ135_PIN));
    delay(100);
  }

  val = val / totalSamples;
  val = val / RO_CLEAN_AIR_FACTOR;

  // Calibration Done
  display.clearDisplay();
  display.setCursor(0, 25);
  display.setTextSize(2);
  display.println("Done!");
  display.display();
  delay(1000);

  return val;
}

// -----------------------
// FUNCTION: CALCULATE RS
// -----------------------
float calculateResistance(int raw_adc) {
  if (raw_adc == 0) raw_adc = 1;
  float sensor_volt = raw_adc * (5.0 / 1023.0);
  float RS = ((5.0 * RL_VALUE) / sensor_volt) - RL_VALUE;
  return RS;
}

// -----------------------
// FUNCTION: LOADING ANIMATION
// -----------------------
void loadingAnimation() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(20, 20);
  display.println("Loading...");
  display.display();

  for (int percent = 0; percent <= 100; percent++) {
    display.fillRect(20, 40, 88, 10, SSD1306_BLACK); // Clear previous bar
    display.drawRect(20, 40, 88, 10, SSD1306_WHITE); // Outline

    int barWidth = map(percent, 0, 100, 0, 86);
    display.fillRect(22, 42, barWidth, 6, SSD1306_WHITE); // Fill bar

    display.setCursor(50, 55);
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE, SSD1306_BLACK); // White text, black background
    display.print(percent);
    display.print("%");

    display.display();
    delay(30); // Speed of loading
  }

  delay(500); // Small pause after loading
  display.clearDisplay();
}
