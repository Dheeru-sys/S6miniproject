# Paddy Quality & Weight Monitor

A real-time monitoring system designed to measure the weight and moisture content of paddy (rice). This project uses an Arduino to interface with a load cell for precision weighing and a moisture sensor to determine if the paddy is "Wet" or "Dry" based on humidity thresholds.

## 🚀 Features

* **Precision Weighing:** Uses the HX711 amplifier and load cell for accurate weight sensing in Kilograms.
* **Moisture Detection:** Real-time humidity calculation using an analog soil moisture sensor.
* **Smart Classification:** Automatically labels paddy as **Wet** or **Dry** based on a 5% humidity threshold.
* **Scrolling Display:** A 16x2 LCD shows weight on the top row and a scrolling status message on the bottom row.

## 🛠️ Hardware Requirements

* **Microcontroller:** Arduino Uno
* **Sensors:** * HX711 Load Cell Amplifier
    * Load Cell 
    * Analog Moisture Sensor
* **Display:** 16x2 LCD Display (Parallel interface)
* **Others:** Jumper wires, PCB, and a 10k Potentiometer (for LCD contrast).

## 🔌 Pin Configuration

| Component | Arduino Pin | Function |
| :--- | :--- | :--- |
| **HX711** | Pin 3 | DT (Data) |
| **HX711** | Pin 2 | SCK (Clock) |
| **Moisture Sensor** | A0 | Analog Input |
| **LCD RS** | Pin 7 | Register Select |
| **LCD Enable** | Pin 6 | Enable |
| **LCD D4-D7** | Pins 5, 4, 9, 10 | Data Lines |

## 🏁 Getting Started

### Prerequisites
You will need to install the following libraries in your Arduino IDE:
1.  **HX711 Arduino Library** by Bogdan Necula.
2.  **LiquidCrystal** (Built-in).

### Installation & Setup
1.  **Calibration:** Note that the `calibration_factor` is currently set to `-7050`. You may need to adjust this value to get an accurate reading for your specific load cell.
2.  **Moisture Mapping:** The code maps analog values `1009` (dry) and `684` (wet) to `0-100%`. You should test your sensor in open air and submerged in water to tweak these values for better accuracy.
3.  **Upload:** Connect your Arduino and upload the provided `.ino` sketch.

## 📖 How It Works

* **Weight Sensing:** The `scale.get_units(5)` function takes an average of 5 readings to provide a stable weight output.
* **Humidity Logic:**
    * **>= 5%:** Classified as **Wet Paddy**.
    * **< 5%:** Classified as **Dry Paddy**.
* **Scrolling Text:** Since the message "Humidity: XX% Wet Paddy" is longer than 16 characters, the `scrollText()` function ensures the entire status is readable on the LCD.

## 📄 License
This project is open-source. Feel free to modify and improve it for your own agricultural applications!
