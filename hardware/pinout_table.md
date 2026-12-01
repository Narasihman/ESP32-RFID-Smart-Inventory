# Hardware Wiring & Pin Configuration

> **Power Warning:** Connect the **MFRC522 RFID Reader** strictly to **`3.3V`**. Supplying `5V` will permanently damage the module. Connect the **16x2 I2C LCD** to **`VIN (5V)`** for proper backlight brightness and character contrast.

## Complete ESP32 Pinout Table

| Component | Module Pin | ESP32 GPIO / Pin | Interface & Notes |
| :--- | :--- | :--- | :--- |
| **MFRC522 RFID Reader** | `3.3V` | `3V3` | `3.3V` Power Supply (**Do not use `5V`**) |
| | `GND` | `GND` | Common Ground |
| | `RST` | `GPIO 27` | Reset Pin |
| | `SDA (SS)` | `GPIO 5` | VSPI Chip Select (SS) |
| | `MOSI` | `GPIO 23` | VSPI Master Out Slave In |
| | `MISO` | `GPIO 19` | VSPI Master In Slave Out |
| | `SCK` | `GPIO 18` | VSPI Serial Clock |
| | `IRQ` | *Not Connected* | Leave floating |
| **16x2 I2C LCD Display** | `VCC` | `VIN (5V)` | `5V` Power Supply for LCD backlight |
| | `GND` | `GND` | Common Ground |
| | `SDA` | `GPIO 21` | Default ESP32 I2C Data |
| | `SCL` | `GPIO 22` | Default ESP32 I2C Clock |
| **Active Buzzer** | `+` (Positive / Long) | `GPIO 25` | Digital Output (Audio feedback) |
| | `-` (Negative / Short) | `GND` | Common Ground |
| **Green Status LED** | Anode (`+` / Long) | `GPIO 26` | Connect in series with a **`220Ω` resistor** |
| | Cathode (`-` / Short) | `GND` | Common Ground |
| **Red Alert LED** | Anode (`+` / Long) | `GPIO 33` | Connect in series with a **`220Ω` resistor** |
| | Cathode (`-` / Short) | `GND` | Common Ground |

## Bus Summary

* **SPI Bus (RFID MFRC522):** `SCK = 18`, `MISO = 19`, `MOSI = 23`, `SS = 5`, `RST = 27`
* **I2C Bus (16x2 LCD, Address `0x27`):** `SDA = 21`, `SCL = 22`
* **Indicators (GPIO):** `Buzzer = 25`, `Green LED = 26`, `Red LED = 33`
