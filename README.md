# 🌿 Green Control

Green Control is an automated, smart plant monitoring and watering system. It combines hardware (ESP32 microcontrollers and various environmental sensors), a Python backend (FastAPI), and a web-based frontend to provide real-time metrics and intelligent irrigation.

## 🚀 Features

*   **Real-time Environment Monitoring**: Tracks crucial plant health metrics including:
    *   🌡️ Air Temperature & Humidity (DHT22)
    *   🌱 Soil Moisture
    *   🌧️ Rain Detection
    *   💧 Water Reservoir Level
    *   ☀️ Ambient Light Intensity (LDR)
*   **Intelligent Auto-Watering**: Automatically triggers a water pump when the soil is dry and there's no rain, ensuring your plants only get water when they truly need it. Built-in protection prevents the pump from running if the water reservoir is empty.
*   **FastAPI Backend**: A lightweight, fast backend that reads serial data from the ESP32 and serves it via a RESTful JSON API.
*   **Interactive Dashboard**: A frontend interface built with HTML/CSS/JS to visualize the sensor data and system status.

## 🛠️ Architecture

1.  **Hardware (ESP32)**: C++ code (`esp32Code/esp32_code.ino`) reads data from analog and digital sensors, makes local decisions about pump activation, and streams the data over a Serial connection.
2.  **Backend (Python)**: A FastAPI application (`backend/main.py`) continuously reads the serial stream from the ESP32, parses the sensor values, and exposes the latest state at the `/api` endpoint.
3.  **Frontend**: A simple web application (`frontend/`) that fetches the latest data from the backend and displays it in a user-friendly dashboard.

## ⚙️ Hardware Components

*   **ESP32** Microcontroller
*   **DHT22** Temperature and Humidity Sensor
*   **Soil Moisture Sensor** (Analog & Digital)
*   **Rain Drops Sensor** (Analog & Digital)
*   **Water Level Sensor**
*   **LDR** (Light Dependent Resistor)
*   **L298N Motor Driver**
*   **Water Pump** (DC)

## 💻 Setup and Installation

### 1. Hardware Setup (ESP32)

1.  Open the `esp32Code/esp32_code.ino` file using the Arduino IDE.
2.  Install the required libraries (e.g., `DHT sensor library` by Adafruit).
3.  Connect the sensors to the ESP32 according to the pins defined in the code:
    *   DHT22: Pin 23
    *   Soil Moisture AO: 34, DO: 26
    *   Rain AO: 35, DO: 27
    *   Water DO: 25
    *   LDR AO: 32, DO: 33
    *   L298N IN1: 5, IN2: 18, ENA: 19
4.  Upload the code to your ESP32.

### 2. Backend Setup

1.  Ensure you have Python 3.8+ installed.
2.  Install the required dependencies:
    ```bash
    pip install fastapi uvicorn pyserial
    ```
3.  Update the `SERIAL_PORT` variable in `backend/main.py` (e.g., `COM3` on Windows or `/dev/ttyUSB0` on Linux) to match your ESP32's connection port.
4.  Start the FastAPI server:
    ```bash
    cd backend
    python main.py
    ```
    The API will be available at `http://localhost:8007/api`.

### 3. Frontend Setup

1.  Simply open `frontend/index.html` in your favorite web browser. 
2.  The dashboard will automatically begin fetching and displaying data from the local FastAPI backend.

## 📄 License

This project is open-source and available under the MIT License.
