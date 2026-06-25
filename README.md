ESP32 Lab 3: PWM Buzzer & Button Controller
Repurposed lab to learn how ESP32 works, and to present to middle school students.

---

# 📝 Project Description

This project configures an ESP32 microcontroller to read digital inputs from two push buttons and generate specific audio frequencies using the LEDC PWM (Pulse Width Modulation) peripheral. The program infinitely polls the buttons and drives a passive buzzer to play different tones based on user input.

---

##  ✨ Features

* **Button 0 (GPIO 4):** Triggers a low-pitch 100 Hz tone at a 60% duty cycle for exactly 5 seconds.
* **Button 1 (GPIO 5):** Triggers a high-pitch 1000 Hz tone at a 70% duty cycle for exactly 5 seconds.
* Utilizes FreeRTOS delays to manage playback time without triggering watchdog timer resets.
* Uses internal pull-up resistors for the buttons, eliminating the need for external resistors on the input pins.

---

## 🛠️ Hardware Requirements

* 1x ELEGOO ESP32 Development Board (ESP32-WROOM-32)
* 2x Tactile Push Buttons
* 1x Passive Buzzer
* 1x 220Ω Resistor
* Breadboard & Jumper Wires
* USB-C Data Cable

---

## 🔌 Wiring & Pinout

| Component | ESP32 Pin | Connection Details                                   |
| :-------- | :-------- | :--------------------------------------------------- |
| **Button 0**  | GPIO 4    | Connect one side to D4, the diagonal side to GND.    |
| **Button 1**  | GPIO 5    | Connect one side to D5, the diagonal side to GND.    |
| **Buzzer**    | GPIO 18   | Connect D18 to a 220Ω resistor, then to the buzzer. |
| **Ground**    | GND       | Common ground rail for all components.               |

---

## 💻 Software Prerequisites

To build and flash this project, you will need:
* **Visual Studio Code**
* **Espressif ESP-IDF Extension** for VS Code
* **Silicon Labs CP210x USB to UART Bridge VCP Driver** (for Windows to recognize the ESP32)

---

## 🚀 How to Build and Run

1.  Clone this repository to your local machine.
2.  Open the project folder (`ESP32_Mom_Presentation`) in VS Code.
3.  Ensure your ESP32 is plugged in and recognized by your computer (e.g., `COM5`).
4.  Using the ESP-IDF extension, set your target to `esp32`.
5.  Click the **Build, Flash, and Monitor** (💥) button at the bottom of VS Code, or open the ESP-IDF terminal and run:

    ```
    idf.py build flash monitor
    ```

6.  Once the terminal displays `"Starting polling loop..."`, press the buttons on your breadboard to hear the tones!

## ⚠️ Notes

The LEDC PWM resolution is set to 8-bit (0-255) to comfortably support the 1000 Hz frequency requirement without causing internal clock division errors (`div_param=0`).

---

## 🧠 Concepts Demonstrated

* **GPIO Interfacing**: Configuring digital inputs with internal pull-up resistors to read button states safely without floating pins.
* **Hardware PWM (LEDC)**: Using the ESP32's dedicated LED Control (LEDC) peripheral to generate precise hardware-driven Pulse Width Modulation signals.
* **Audio Generation**: Manipulating PWM frequency (Hz) and duty cycle to create distinct audible tones via a passive buzzer.
* **FreeRTOS Task Management**: Utilizing `vTaskDelay` within an infinite polling loop to yield processor time back to the RTOS, preventing Task Watchdog Timer (TWDT) crashes.
* **Embedded C Programming**: Writing hardware-level C code using the official Espressif IoT Development Framework (ESP-IDF) and standard toolchains.
