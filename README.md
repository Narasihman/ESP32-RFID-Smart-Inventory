# ESP32-RFID-Smart-Inventory
IoT-Based smart inventory management system using esp32,RFID and Google sheets , Google Apps script
Don't forgot to check video demonstration 👉YouTube Video: https://youtu.be/FtmyNRQaYdk👈

ESP32 RFID Smart Inventory Management System 🌟

An IoT-based inventory tracking system using ESP32, MFRC522 RFID, and Google Sheets for real-time item identification and cloud data logging.

"Project Banner" (assets/project_banner.png)

1. Project Introduction

The Smart Inventory Management System is an IoT-based, contactless item-tracking prototype developed using an ESP32 microcontroller, MFRC522 (13.56 MHz) RFID reader, 16x2 I2C LCD, status LEDs, an active buzzer, and Google Sheets.

Traditional manual inventory registers require manual data entry and can introduce human errors. This project simplifies inventory recording through RFID technology.

When an RFID-tagged item is scanned, the ESP32 reads its unique identification number (UID), checks it against a locally stored item catalog, displays the result on the LCD, and sends valid scan details to Google Sheets through Wi-Fi.

2. Project Objectives

- Automated Item Identification: Identify inventory items using contactless RFID technology.
- Real-Time Data Logging: Automatically record valid scans in Google Sheets through Wi-Fi.
- Instant User Feedback: Display scan results using an LCD, LEDs, and buzzer.
- Card Validation: Differentiate registered RFID tags from unknown tags.
- Low-Cost Implementation: Develop an affordable and expandable inventory monitoring prototype.

3. Project Prototype

"Smart Inventory Management System Prototype" (assets/prototype_setup.jpg)

Physical prototype developed using ESP32, RFID reader, LCD, LEDs, and buzzer.

4. Hardware Components

S.No| Component| Specification| Quantity
1| ESP32 Development Board| ESP32-WROOM-32, DevKit V1| 1
2| RFID Reader| MFRC522, 13.56 MHz| 1
3| RFID Cards/Tags| 13.56 MHz| 4+
4| LCD Display| 16x2 I2C, Address 0x27| 1
5| Active Buzzer| 3.3V–5V| 1
6| Green LED| 5mm| 1
7| Red LED| 5mm| 1
8| Resistors| 220Ω| 2
9| Breadboard and Jumper Wires| Male-to-Male / Male-to-Female| 1 Set

5. Circuit Diagram

"ESP32 RFID Smart Inventory Circuit Diagram" (hardware/circuit_diagram.png)

The circuit connects the ESP32 with the MFRC522 RFID reader, LCD display, two status LEDs, and an active buzzer.

GPIO Connection Table

Component| Module Pin| ESP32 Pin
MFRC522| SDA / SS| GPIO 5
MFRC522| SCK| GPIO 18
MFRC522| MOSI| GPIO 23
MFRC522| MISO| GPIO 19
MFRC522| RST| GPIO 27
MFRC522| 3.3V| 3V3
MFRC522| GND| GND
MFRC522| IRQ| Not Connected
LCD| SDA| GPIO 21
LCD| SCL| GPIO 22
LCD| VCC| VIN / 5V*
LCD| GND| GND
Green LED| Anode (+)| GPIO 26 via 220Ω
Green LED| Cathode (-)| GND
Red LED| Anode (+)| GPIO 33 via 220Ω
Red LED| Cathode (-)| GND
Active Buzzer| Positive (+)| GPIO 25*
Active Buzzer| Negative (-)| GND

Important hardware notes:

- MFRC522 must be powered using 3.3V. Never connect its VCC to 5V.
- Use a common ground for all components.
- Each LED must have a 220Ω series current-limiting resistor.
- If the LCD is powered from 5V, ensure its I2C signals are not pulled up to 5V. Use a suitable bidirectional logic-level shifter or 3.3V pull-ups.
- Use a transistor driver for the buzzer if its current exceeds the ESP32 GPIO output rating.

6. System Signal Flow

       [RFID Card / Tag]
                |
          13.56 MHz
                |
                v
        [MFRC522 Reader]
                |
              SPI
                |
                v
          [ESP32 Board]
                |
        [UID Identification]
                |
        [Catalog Validation]
                |
          +-----+-----+
          |           |
        VALID       UNKNOWN
          |           |
          v           v
      [LCD Item]  [Access Denied]
          |           |
      [Green LED]  [Red LED]
          |           |
       1 Beep       3 Beeps
          |
          v
     [Wi-Fi / HTTPS]
          |
          v
 [Google Apps Script]
          |
          v
   [Google Sheets]
   Timestamped Log

7. Working Principle

1. System Initialization

When powered on, the ESP32 initializes the RFID reader, LCD display, and GPIO peripherals. It connects to the configured Wi-Fi network and displays the system-ready message.

2. RFID Tag Detection

When an RFID-tagged item is brought near the MFRC522 reader, the module reads its unique hexadecimal UID through SPI communication.

3. Local Database Lookup

The ESP32 converts the UID into a readable hexadecimal string and searches for a matching entry in its internal "catalog[]" array.

4. Registered Item Handling

When a registered tag is detected:

- The LCD displays the registered item name.
- The ESP32 sends the UID, item name, and "IN_STOCK" status to Google Apps Script.
- Google Apps Script records the scan timestamp and appends a new row to Google Sheets.
- The Green LED turns ON and the buzzer produces one confirmation beep.

5. Unregistered Tag Handling

When an unknown tag is detected:

- The LCD displays "Access Denied!" and "Invalid Card".
- The Red LED turns ON.
- The buzzer produces three warning beeps.
- No inventory row is sent to Google Sheets.

6. System Reset

After processing the scan, the ESP32 halts the RFID communication session and returns the LCD to the system-ready screen.

8. Software and Technologies

Category| Technology
Microcontroller| ESP32
Firmware Development| Arduino IDE
Programming Language| Embedded C++
RFID Communication| SPI
Display Communication| I2C
Wireless Connectivity| Wi-Fi
Cloud Backend| Google Apps Script
Cloud Data Storage| Google Sheets
Data Transfer| HTTPS GET

Libraries Used

- "MFRC522" – RFID reader communication.
- "LiquidCrystal_I2C" – LCD display control.
- "WiFi.h" – ESP32 Wi-Fi connectivity.
- "HTTPClient.h" – HTTP/HTTPS requests.
- "WiFiClientSecure.h" – Secure HTTPS communication.
- "SPI.h" – SPI communication.
- "Wire.h" – I2C communication.

9. Project Demonstration

Watch the complete working demonstration, including RFID scanning, hardware operation, and Google Sheets integration.

""ESP32 RFID Smart Inventory Demo" (https://img.youtube.com/vi/FtmyNRQaYdk/0.jpg)" (https://youtu.be/FtmyNRQaYdk)

YouTube Video: https://youtu.be/FtmyNRQaYdk

10. Repository Structure

ESP32-RFID-Smart-Inventory/
│
├── README.md
│
├── firmware/
│   └── smart_inventory.ino
│
├── cloud_script/
│   └── Code.gs
│
├── hardware/
│   ├── circuit_diagram.png
│   └── pinout_table.md
│
└── assets/
    ├── project_banner.png
    ├── prototype_setup.jpg
    ├── rfid_scanning.jpg
    ├── lcd_output.jpg
    ├── google_sheet_log.png
    └── demo_scan.gif

11. How to Upload and Run the Project

Step 1: Set Up Google Sheets

1. Create a new Google Spreadsheet.
2. Rename the worksheet to "Sheet1".
3. Add the following column headers:

Column| Header
A| Timestamp
B| Tag UID
C| Item Name
D| Status

Step 2: Configure Google Apps Script

1. Open Extensions → Apps Script.
2. Paste the code from "cloud_script/Code.gs".
3. Save the script.
4. Select Deploy → New deployment.
5. Choose Web app.
6. Set Execute as to Me.
7. Set Who has access according to your deployment requirements.
8. Authorize the script and deploy it.
9. Copy the generated Web App URL ending in "/exec".

Step 3: Configure Arduino IDE

1. Install Arduino IDE.
2. Install the ESP32 board package using Boards Manager.
3. Select ESP32 Dev Module or DOIT ESP32 DEVKIT V1.
4. Select the appropriate COM port.
5. Install the following libraries through Library Manager:
   - MFRC522
   - LiquidCrystal_I2C

Step 4: Configure Firmware

Open "firmware/smart_inventory.ino".

Enter your Wi-Fi credentials and Google Apps Script URL:

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

String scriptURL = "YOUR_GOOGLE_APPS_SCRIPT_WEB_APP_URL";

Important: Do not upload actual Wi-Fi credentials or private deployment secrets to a public GitHub repository.

Step 5: Register RFID Cards

1. Connect the ESP32 to your laptop.
2. Upload the firmware.
3. Open Serial Monitor at 115200 baud.
4. Scan an RFID card.
5. Read the UID printed in Serial Monitor.
6. Add the UID and corresponding item name to the "catalog[]" array.
7. Repeat for other RFID cards.
8. Upload the updated firmware.

Example:

InventoryItem catalog[] = {
    {"YOUR_FIRST_UID", "Item_1"},
    {"YOUR_SECOND_UID", "Item_2"}
};

Replace the example UIDs with the actual UIDs obtained from your RFID cards.

Step 6: Test the System

- Scan a registered RFID card and verify that the item is displayed and recorded in Google Sheets.
- Scan an unregistered RFID card and verify that access is denied.
- Check the LCD, LEDs, buzzer, and Google Sheets output.

12. Future Improvements

- Add more RFID-tagged inventory items.
- Introduce stock quantity management.
- Develop a web-based inventory dashboard.
- Add inventory search and reporting features.
- Improve error handling and network reconnection.

13. Learning Outcomes

Through this project, I gained practical experience in:

- ESP32 microcontroller programming.
- RFID-based identification and SPI communication.
- I2C LCD interfacing.
- Electronic hardware integration.
- Wi-Fi connectivity and HTTPS communication.
- Google Apps Script integration.
- Cloud-based data logging.

14. Author

Developed as a practical learning project focused on Embedded Systems, Electronics, and Internet of Things (IoT).

Project: IoT Smart Inventory Management System
Controller: ESP32
Core Technologies: RFID, Embedded C++, Wi-Fi, Google Sheets

---

⭐ If you find this project useful, consider giving this repository a star!
