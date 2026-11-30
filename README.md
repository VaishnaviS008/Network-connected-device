_car_parking_with_OLED_and_THINGSPEAK_.ino contains the code of the project
THE IMAGES OF THE SMART PARKING SYSTEM.pdf contains the hardware images and the ThingSpeak images
// Thing speak entry.pdf contains the Cloud data interpretations
# SmartPark Lite – IoT-Based Smart Parking Slot Availability Monitoring System
# Project Overview
SmartPark Lite is an IoT-based smart parking monitoring system developed using an ESP32 microcontroller and IR sensor modules.
The project enables real-time local monitoring through an OLED display and remote visualization through the ThingSpeak dashboard.
# Components Required
1 ESP32
2 IR Sensor Modules
2 LEDs
2 220 Ω Resistors
1 OLED Display
1 Breadboard
Jumper Wires
# Software and Technologies Used
Used ThingSpeak for the cloud data storing and visualization.
# Working Principle
The system uses two IR sensors to monitor two parking slots.
Each IR sensor detects the presence of an object in its respective parking slot.
The ESP32 reads the sensor output and determines the occupancy status.
The ESP32 uses the ThingSpeak Write API to transmit the readings to the corresponding channel fields.
The cloud platform stores the incoming data and makes it available for visualization and monitoring.
# Cloud Data Visualization
ThingSpeak provides visual representations of the received sensor readings.
Two Lamp widgets were configured:
Lamp 1: Represents the occupancy status of Parking Slot 1.
Lamp 2: Represents the occupancy status of Parking Slot 2.
The lamps are configured to turn ON when the corresponding field value is greater than 0.5.
Value 0->Lamp OFF->Vacant.
Value 1->Lamp ON->Occupied.
# Program Implementation
Programs is used for:
Initializing the sensors, LEDs and OLED display.
Establishing Wi-Fi connectivity.
Reading the sensor values.
Determining parking slot occupancy.
Updating the OLED display.
Controlling the LEDs according to the sensor readings.
Sending sensor data to the ThingSpeak cloud channel.
# Wi-Fi Connectivity and Reconnection
Wi-Fi connectivity allows the ESP32 to communicate with the ThingSpeak cloud platform.
The system should monitor the connection status and attempt to reconnect when the Wi-Fi connection is interrupted.
This helps maintain communication between the hardware and the cloud platform.
# Offline Data Buffering
Offline data buffering is used to temporarily store sensor readings when Wi-Fi connectivity is unavailable.
After the Wi-Fi connection is restored, the buffered readings can be transmitted to the ThingSpeak cloud platform.
