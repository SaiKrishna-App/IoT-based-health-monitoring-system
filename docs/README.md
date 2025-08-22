# ESP32 IoT Health Monitoring System (Simulation)

##  Overview
This project simulates a **health monitoring IoT system** using:
- **ESP32** as the microcontroller
- **DS18B20 temperature sensor** for body temperature
- **Potentiometer** simulated as a **pulse sensor**
- **ThingSpeak** as cloud service 

The system measures temperature and pulse rate, sends them to ThingSpeak, and can be fetched into a web dashboard for monitoring.

---

## Simulation Setup (Wokwi)
1. Open [Wokwi](https://wokwi.com).
2. Import the provided project JSON (`.wokwi` file).
3. Components included:
   - ESP32 Devkit
   - DS18B20 temperature sensor
   - Potentiometer (simulating pulse sensor)
   - Breadboard for wiring
4. Run the simulation and open the Serial Monitor to view logs.

---

##  Connections
See [Connections.md](./Connections.md) for detailed wiring.

---

##  IoT Data Flow
1. ESP32 reads:
   - Temperature (°C) from temperature sensor
   - Pulse rate (BPM) from potentiometer
2. Sends data via Wi-Fi to **ThingSpeak** channel.
3. ThingSpeak stores data and provides API.
4. A **Flask webapp** fetches the live data and displays it.

---

##  Running the Flask WebApp
1. Install dependencies:
   ```bash
   pip install flask requests
