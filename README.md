# Touch Beeper for CrowPanel ESP32-C3 1.28" - OFFICIAL PINOUT

## What is this for?

For [CrowPanel -ESP32 Display-1.28inch(R) 240*240 Round IPS Display Capacitive Touch SPI Screen](https://www.elecrow.com/crowpanel-esp32-display-1-28-r-inch-240-240-round-ips-display-capacitive-touch-spi-screen.html?srsltid=AfmBOoqTZhvXPv92zqs5SU79ZQF5NQ9UxuVKl2C6e7UktwvNuZZ3DKfC)

## What does it do?

This `touch_beeper_simple.ino`:
- ✅ Works immediately - no library setup needed
- ✅ Tests that beeper (GPIO3) and touch work correctly
- ✅ Shows frequency in Serial Monitor with ASCII bar graph
Note: No display output

## Confirmed Pin Configuration

Based on the official schematic [CrowPanel_ESP32_Display_1_28_R__Inch_V1_0_240507.pdf](https://www.elecrow.com/download/product/CrowPanel/ESP32-HMI/1.28-DIS12824D/CrowPanel_ESP32_1.28-inch_V1.0_240507.zip):

```cpp
// BEEPER (from schematic)
#define BEEPER_PIN 3

// TOUCH CONTROLLER (CST816S)
#define I2C_SDA 4
#define I2C_SCL 5
```

## Quick Start

### 1. Install Arduino IDE and ESP32 Support

Follow the official Elecrow tutorials:
- https://www.elecrow.com/wiki/CrowPanel_ESP32_1.28-inch_Round_Display.html
- https://www.elecrow.com/wiki/ESP32_1.28-inch_Round_Display_Tutorial.html#tutorial-on-arduino-ide

Key points:
- Install ESP32 board support
- Board selection: **ESP32C3 Dev Module**
- Set **upload speed to 115200**, otherwise you get the error:

```
A fatal error occurred: The chip stopped responding
```

### 2. Upload the Code

1. Open `touch_beeper_final.ino`
2. Connect the CrowPanel to your computer via USB
3. A USB-C socket won't power the board because it lacks CC power negotiation resistors. You have to use a USB-A to USB-C cable or some other workaround
4. Select:
   - **Board:** ESP32C3 Dev Module
   - **Port:** (your COM port)
5. Keep pressing the boot button while you reset the board
6. Click **Upload**

## How It Works

### Touch Control
- **Slide UP** → Higher pitch (up to 3000 Hz)
- **Slide DOWN** → Lower pitch (down to 200 Hz)
- **Release** → Sound stops

### Serial Monitor Output
Open the Serial Monitor (115200 baud) to see:
- Initialization status
- Touch coordinates
- Current frequency in real-time

## Official Resources

- **Wiki Tutorial:** https://www.elecrow.com/wiki/ESP32_1.28-inch_Round_Display_Tutorial.html
- **GitHub Repository:** https://github.com/Elecrow-RD/CrowPanel--ESP32-Display-1.28-R-inch-240240
- **Schematic:** Included in GitHub repo
- **Product Page:** https://www.elecrow.com/

## This board includes

This board includes:
- **GC9A01 1.28" round IPS display** (240×240)
- **CST816S capacitive touch** controller
- **Passive buzzer** (GPIO3)
- **Vibration motor** (via PI4IOE5V9536 I/O expander)
- **PCF8563 RTC** (I2C)
- **Rotary encoder** with button
- **User button** (GPIO1)
- **WiFi & Bluetooth** (ESP32-C3)
