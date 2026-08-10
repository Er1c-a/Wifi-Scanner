WiFi Scanner

An ESP32/Arduino-based WiFi scanner that cycles through nearby wireless networks and displays real-time signal strength. Includes a toggle mode to isolate and track a single network's signal strength over time.

Features:
* Scans and cycles through all nearby WiFi networks
* Displays live signal strength (RSSI) for each network
* Toggle switch to lock onto a single network and monitor its signal strength continuously
* Built on an ESP32 microcontroller

Hardware:
* ESP32 development board
* LED display of any kind
* button switch
  
How It Works:

The ESP32 uses its built-in WiFi radio to perform periodic network scans, reading the RSSI (signal strength) of each detected access point. In default mode, it cycles through all visible networks. When the toggle switch is engaged, it instead focuses on a single selected network and continuously polls its signal strength, useful for tasks like antenna placement testing or signal troubleshooting.

Getting Started
1. Clone this repository
2. Open the project in the Arduino IDE or PlatformIO
3. Install any required libraries (see platformio.ini or top of main.cpp/.ino file)
4. Select your ESP32 board and COM port
5. Upload the code to your ESP32

Author

Eric Advincula
