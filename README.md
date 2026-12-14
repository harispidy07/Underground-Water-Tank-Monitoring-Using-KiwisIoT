# Underground Water Tank Monitoring Using KiwisIoT 💧

## About the Project

The **Underground Water Tank Monitoring System Using KiwisIoT** is an IoT-based project designed to monitor the water level inside an underground storage tank.

This project uses an ESP8266 NodeMCU and an HC-SR04 ultrasonic sensor to measure the distance between the sensor and the water surface. The ESP8266 processes the distance measurement and calculates the available water level inside the tank.

The collected information is transmitted to the KiwisIoT cloud platform through Wi-Fi, allowing users to monitor the tank's water level, percentage, and status through an online dashboard.

This project provides a simple way to understand how IoT technology can support remote water storage monitoring.

## Features

- Underground water tank level monitoring.
- Ultrasonic-based distance measurement.
- Water level percentage calculation.
- Tank status identification.
- Real-time data transmission through Wi-Fi.
- Cloud-based monitoring using KiwisIoT.
- Remote dashboard visualization.

## Hardware Components

- ESP8266 NodeMCU
- HC-SR04 Ultrasonic Sensor
- 1kΩ resistor
- 2kΩ resistor
- Connecting wires
- Regulated power supply

## Circuit Connections

| HC-SR04 Sensor | ESP8266 NodeMCU            |
| -------------- | -------------------------- |
| VCC            | VIN / suitable 5V supply   |
| GND            | GND                        |
| TRIG           | D5                         |
| ECHO           | D6 through voltage divider |

**Important:** The HC-SR04 ECHO output is commonly 5V. Use a voltage divider or suitable logic-level shifter before connecting it to the ESP8266 GPIO. The ESP8266 operates with 3.3V GPIO logic.

Install the ultrasonic sensor at the top of the tank, facing the water surface.

## KiwisIoT Dashboard

The KiwisIoT platform is used to receive and visualize the underground water tank monitoring information.

The project can send the following information to the dashboard:

| Channel   | Data    | Description            |
| --------- | ------- | ---------------------- |
| Channel 0 | Integer | Water level percentage |
| Channel 1 | String  | Tank status            |

The tank status can indicate conditions such as:

- EMPTY
- LOW
- MEDIUM
- HIGH
- FULL
- SENSOR ERROR

Users can monitor the available water level and tank condition remotely through the KiwisIoT dashboard.

## How It Works

The HC-SR04 ultrasonic sensor is installed at the top of the underground tank, facing the water surface.

The sensor sends ultrasonic waves and measures the time taken for the reflected waves to return.

The ESP8266 receives the echo duration and calculates the distance between the sensor and the water surface.

Using the configured empty and full reference distances, the controller calculates the water level percentage and identifies the current tank condition.

The ESP8266 sends the calculated water level and tank status to the KiwisIoT platform through Wi-Fi.

Users can then monitor the tank information remotely through the dashboard.

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Arduino Library
- PubSubClient dependency

**KiwisIoT Library:** The KiwisIoT library is included in the KiwisIoT GitHub repository. You can use the repository's included library files when setting up the project in Arduino IDE.

## Applications

- Underground water storage monitoring.
- Residential water tank monitoring.
- Agricultural water storage systems.
- Smart water management applications.
- Remote water-level monitoring.
- Educational IoT projects.

## Future Improvements

- Add automatic water pump control.
- Introduce low-water-level alerts.
- Add water consumption monitoring.
- Include historical water-level reports.
- Implement mobile notifications.
- Add overflow prevention features.

## Disclaimer

This project is intended for educational and prototype water-level monitoring applications. The HC-SR04 is not waterproof and should be protected from moisture and condensation. For permanent underground tank installations, use a suitable waterproof ultrasonic sensor and a protected electrical enclosure.

The water-level calculation depends on correct tank measurements and sensor calibration. The system should not be used as the only protection against tank overflow or pump dry running.

## Project Tutorial

Explore the complete project tutorial on Hackster.io:

**[Underground Water Tank Monitoring Using KiwisIoT](https://www.hackster.io/harispidy07/underground-water-tank-monitoring-using-kiwisiot-71a916)**

## Useful KiwisIoT Links

🌐 **KiwisIoT Website:**  
https://kiwisiot.in/

🚀 **KiwisIoT Example Projects:**  
https://github.com/Kiwistron/KiwisIoT-Projects

---

## Happy Building! 🚀

Thanks for visiting this project! I hope it helps you explore how ultrasonic sensors and IoT technology can make underground water tank monitoring easier and smarter.

Keep experimenting, keep building, and keep exploring IoT with **KiwisIoT!**
