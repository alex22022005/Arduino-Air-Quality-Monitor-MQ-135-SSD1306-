# Arduino Air Quality Monitor (MQ-135 & SSD1306)

Arduino project to monitor air quality (CO, NH3, NO2) using an MQ-135 gas sensor. Displays real-time PPM readings on an SSD1306 OLED screen and triggers a buzzer alarm if levels exceed safe thresholds. Features a startup loading animation and sensor calibration routine.

---

## 🚀 Features

* **Real-time Monitoring:** Tracks Carbon Monoxide (CO), Ammonia (NH3), and Nitrogen Dioxide (NO2) concentrations.
* **Visual Display:** Shows PPM (Parts Per Million) readings on a crisp SSD1306 OLED display.
* **Audible Alarm:** A buzzer activates if any gas level exceeds predefined safe thresholds.
* **Sensor Calibration:** Includes an automatic calibration routine on startup to establish a "clean air" baseline ($R_o$).
* **Loading Animation:** A simple loading bar provides visual feedback while the sensor is calibrating.

---

## 🛠️ Hardware Required

* Arduino (Uno, Nano, or any compatible board)
* MQ-135 Air Quality Sensor Module
* SSD1306 0.96" I2C OLED Display (128x64)
* 5V Buzzer (Active or Passive)
* Breadboard
* Jumper Wires
* (Optional) 10k $\Omega$ Resistor (if your MQ-135 module doesn't have one for `RL_VALUE`)

---

## 📦 Software & Libraries

* [Arduino IDE](https://www.arduino.cc/en/software)
* [Adafruit_GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
* [Adafruit_SSD1306 Library](https://github.com/adafruit/Adafruit_SSD1306)

You can install these libraries directly from the Arduino IDE Library Manager:
Go to `Tools > Manage Libraries...` and search for `Adafruit GFX` and `Adafruit SSD1306`.

---

## 🔌 Wiring

| Component | Arduino Pin |
| :--- | :--- |
| **MQ-135 (A0)** | `A0` |
| **MQ-135 (VCC)** | `5V` |
| **MQ-135 (GND)** | `GND` |
| **Buzzer (+)** | `D7` |
| **Buzzer (-)**| `GND` |
| **OLED (SDA)**| `A4` (or SDA) |
| **OLED (SCL)**| `A5` (or SCL) |
| **OLED (VCC)**| `5V` |
| **OLED (GND)**| `GND` |

---

## ⚙️ How to Use

1.  **Assemble the Circuit:** Connect all the components according to the wiring table above.
2.  **Install Libraries:** Open the Arduino IDE and install the required libraries.
3.  **Upload the Code:** Open the `.ino` sketch file and upload it to your Arduino board.
4.  **Calibrate (Important!):**
    * When you first power on the device, it will run a calibration sequence (showing the loading bar).
    * **For best results, run this calibration in an area with clean, fresh air (e.g., outdoors or in a well-ventilated room away from gas sources).**
    * The sensor will take samples to set its baseline resistance ($R_o$). This is crucial for accurate PPM readings.
5.  **Monitor:** After the "Done!" message, the device will begin displaying real-time gas readings. If the air quality is poor, the buzzer will sound.

### Customizing Thresholds

You can easily change the alarm thresholds by modifying these lines in the `loop()` function:

```cpp
// Set safe threshold values (adjust as needed)
float CO_threshold = 20.0;   // Carbon Monoxide safe limit (example)
float NH3_threshold = 25.0;  // Ammonia safe limit (example)
float NO2_threshold = 1.0;   // Nitrogen Dioxide safe limit (example)
```
## 📄 License
This project is open-source. Feel free to modify and distribute.
