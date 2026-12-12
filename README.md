# LonoMera

_Hello everyone!_

LonoMera is a small size camera that is inspired by the Kodak Charmera. It uses a XIAO ESP32 S3 Plus module and a bare Ov2640 camera with M12 lens

When unplugged, it works as an instant camera saving 2MP JPEGs to an internal microSD card. When plugged into any computer or phone via USB-C, it automatically switches into a flash drive so you can browse and export your photos without removing the SD card or installing drivers.

## Features

* **Dual-Mode Operation (Auto-Switching):**
  * **Camera Mode (Battery Power):** Boots instantly into standby, snapping `1600×1200` (2MP) warm-toned JPEGs to `/DCIM/IMG_XXXX.JPG` on each press of the side-mounted shutter button.
  * **USB-C Pen Drive Mode (PC Connected):** Hardware `VBUS` voltage sensing automatically unmounts local SD access and exposes the microSD card as a standard USB flash drive over native USB-OTG.
* **Authentic M12 Glass Optics:** Uses a bare 24-pin OV2640 sensor paired with an adjustable **M12 glass lens** with a 650nm IR-cut filter for early-2000s digicam aesthetics.
* **Custom 4-Layer Carrier PCB:** Single-sided top assembly (`F.Cu`) for easy fabrication, dedicated internal `GND` and `+3V3` planes, dual onboard LDOs (`2.8V` analog and `1.2V` core) for clean noise-free sensor power, and dedicated `VBAT`/`GND` solder pads for a 3.7V LiPo pouch cell.
* **Tactile & Visual Feedback:**
  * Sideways edge-actuated shutter switch (`Alps SKRTLAE010`).
  * Addressable **WS2812B RGB status LED** indicating camera status:
    * **Solid Green:** Ready to shoot
    * **White Flash:** Photo captured & saved
    * **Solid Purple:** USB-C Pen Drive Mode active
    * **Blinking Red / Orange:** microSD or camera initialization error

## Hardware Pinout (`XIAO ESP32-S3 Plus`)

| XIAO Pin | ESP32-S3 GPIO | Function | Connection |
| :--- | :---: | :--- | :--- |
| **`D0`** | `GPIO1` | Shutter Button | Sideways switch `SW3` |
| **`D1`–`D7`** | `GPIO2`–`GPIO6` | Camera Data (`Y2`–`Y8`) | 24-pin OV2640 FPC |
| **`D8`** | `GPIO7` | microSD `DAT0` (`MISO`) | MicroSD connector |
| **`D9`** | `GPIO8` | microSD `CLK` (`SCK`) | MicroSD connector |
| **`D10`** | `GPIO9` | VBUS Sense | `10kΩ` / `20kΩ` voltage divider from `VBUS` |
| **`D11`** | `GPIO10` | RGB Status LED | WS2812B DIN |
| **`D12`–`D16`** | `GPIO11`–`GPIO13`, `38`, `39` | Camera Sync, Clocks & `Y9` | `VSYNC`, `HREF`, `PCLK`, `XCLK`, `Y9` |
| **`D17`** | `GPIO40` | microSD `CMD` (`MOSI`) | MicroSD connector |
| **`D18`–`D19`** | `GPIO41`, `GPIO42` | Camera I2C (`SCL` / `SDA`) | `SIOC` / `SIOD` (`4.7kΩ` pull-ups) |

## Build & Firmware Setup

1. **PCB Assembly:**
   * Order the 4-layer carrier PCB (`F.Cu` Signal, `In1.Cu` `GND`, `In2.Cu` `+3V3`, `B.Cu` Signal) with single-sided top SMT assembly.
   * Hand-solder `D3` (`WS2812B`) on the bottom side, reflow/solder the `XIAO ESP32-S3 Plus` (`U6`) onto its castellated pads, and solder your LiPo battery leads (`+` / `-`) to `TP1` (`VBAT`) and `TP2` (`GND`).
   * Insert a **FAT32-formatted microSD card** into the slot and latch the 24-pin OV2640 flex cable into the FPC connector.
2. **Flashing the Firmware (Arduino IDE):**
   * Install the `esp32` board package (v3.x) and `Adafruit NeoPixel` library.
   * Select **Board:** `XIAO_ESP32S3`, **USB CDC On Boot:** `Disabled`, **USB Mode:** `USB-OTG (TinyUSB)`, **PSRAM:** `OPI PSRAM`, **Flash Size:** `16MB (128Mb)`.
   * Hold the **BOOT** button on the XIAO while plugging in USB-C, then click **Upload**.
3. **Focus Calibration:**
   * Twist the notched M12 lens barrel until objects at ~1.5 meters appear sharp in test captures, then secure the lens threads before closing the 3D-printed shell.
  
## CAD

onshape link - https://cad.onshape.com/documents/acc14d4ea938006c643b3ef8/w/1177e26937aade1b7d64faee/e/13c2f35e02980aa92d1ce774?renderMode=0&uiState=6b1d14cc2046cd22cd992bff

## BOM


| Part | Type | Quantity | Unit price (USD) | Line total (USD) | Link | Vendor | Funding | Notes |
| :--- | :--- | :---: | :---: | :---: | :--- | :--- | :--- | :--- |
| 4.7uF 16V 0603 Capacitor (CL10A475KO8NNNC) | Part | 1 | 0.14 | 0.14 | https://www.digikey.my/en/products/detail/samsung-electro-mechanics/CL10A475KO8NNNC/3887442?s=N4IgTCBcDaIMIBkCMAGAggFgOwFYDSA8gBwByZcIAugL5A | | Grant | |
| 100nF 16V 0402 Capacitor (CL05B104KO5NNNC) | Part | 2 | 0.10 | 0.20 | https://www.digikey.my/en/products/detail/samsung-electro-mechanics/CL05B104KO5NNNC/3886659?s=N4IgTCBcDaIMIBkAMBWAQgRiQFgNIHkUA5EuEAXQF8g | | Grant | |
| 1uF 50V 0805 Capacitor (CL21B105KBFNNNE) | Part | 1 | 0.14 | 0.14 | https://www.digikey.my/en/products/detail/samsung-electro-mechanics/CL21B105KBFNNNE/3886687?s=N4IgTCBcDaIMIBkwEYBCyAMBWA0qgYgHLECiIAugL5A | | Grant | |
| 100nF 50V 0805 Capacitor (CC0805KRX7R9BB104) | Part | 1 | 0.18 | 0.18 | https://www.digikey.my/en/products/detail/yageo/CC0805KRX7R9BB104/302874?s=N4IgTCBcDaIMJwAwA5EFYDSAlAGgdiwE4AhYgRkQBYQBdAXyA | | Grant | |
| 1uF 25V 0402 Capacitor (CL05A105KA5NQNC) | Part | 4 | 0.19 | 0.76 | https://www.digikey.my/en/products/detail/samsung-electro-mechanics/CL05A105KA5NQNC/3887103?s=N4IgTCBcDaIMIBkAMBWAggRlQaTSgcgIr5wgC6AvkA | | Grant | |
| WS2812B-B/W Addressable RGB LED | Part | 1 | 0.85 | 0.85 | https://www.digikey.my/en/products/detail/sparkfun-electronics/COM-24837/22321085?s=N4IgTCBcDaIOoGUwA4CMYBCIC6BfIA | | Grant | |
| Hirose DM3D-SF MicroSD Card Connector | Part | 1 | 2.32 | 2.32 | https://www.digikey.my/en/products/detail/hirose-electric-co-ltd/DM3D-SF/1786510?s=N4IgTCBcDaIBIEsBOB7AzgUwAQBECyAzDgLQDKAYlnggMaqk4gC6AvkA | | Grant | |
| Hirose FH12-24S-0.5SH(55) 24P 0.5mm FPC Connector | Part | 1 | 2.41 | 2.41 | https://www.digikey.my/en/products/detail/hirose-electric-co-ltd/FH12-24S-0-5SH-55/1110322?s=N4IgTCBcDaIBIEsBOB7AzgUwAQDE4EYwBaMAFgGUiAGAOgFZy4AKOugSizIAUta6BbfiAC6AXyA | | Grant | |
| 10k 0402 Resistor (RC0402FR-0710KL) | Part | 5 | 0.10 | 0.50 | https://www.digikey.my/en/products/detail/yageo/RC0402FR-0710KL/726523?s=N4IgTCBcDaIEoGEAMAWJYBicC0SDsAjEgNIAyIAugL5A | | Grant | |
| 20k 0402 Resistor (RC0402FR-0720KL) | Part | 1 | 0.10 | 0.10 | https://www.digikey.my/en/products/detail/yageo/RC0402FR-0720KL/726557?s=N4IgTCBcDaIEoGEAMAWJYBicC0SDsYSA0gDIgC6AvkA | | Grant | |
| 4.7k 0402 Resistor (RC0402FR-074K7L) | Part | 2 | 0.10 | 0.20 | https://www.digikey.my/en/products/detail/yageo/RC0402FR-074K7L/2827563?s=N4IgTCBcDaIEoGEAMAWJYBicC0SDsKA0ngDIgC6AvkA | | Grant | |
| Alps SKRTLAE010 Side-Push Tactile Switch | Part | 1 | 0.19 | 0.19 | https://www.digikey.my/en/products/detail/alps-alpine/SKRTLAE010/19529044?s=N4IgTCBcDaIAQGUDSAlAKgGQIIFEAMAjHiALoC%2BQA | | Grant | |
| AP2127K-1.2TRG1 1.2V LDO Regulator | Part | 1 | 0.23 | 0.23 | https://www.digikey.my/en/products/detail/diodes-incorporated/AP2127K-1-2TRG1/4470782?s=N4IgTCBcDaIAQB0AuBBACmAjGA7AaQFpMA6MAFQCUBxTEAXQF8g | | Grant | |
| AP2127K-2.8TRG1 2.8V LDO Regulator | Part | 1 | 0.21 | 0.21 | https://www.digikey.my/en/products/detail/diodes-incorporated/AP2127K-2-8TRG1/4570641?s=N4IgTCBcDaIAQB0AuBBACmAjGA7AaQFowA6ADgBUAlAcUxAF0BfIA | | Grant | |
| Seeed Studio XIAO ESP32-S3 Plus | Part | 1 | 10.72 | 10.72 | https://aliexpress.com | | Grant | |
| 0v2640 2mp | Part | 1 | 8.71 | 8.71 | https://aliexpress.com | | Grant | |
| 3D Printed Enclosure | 3D printed | 1 | 5.00 | 5.00 | https://printlegion.hackclub.com/ | | Grant | |
| PCB Fabrication | PCB | 1 | 4.00 | 4.00 | https://jlcpcb.com/ | | Grant | |
| PCB Assembly | PCB | 1 | 63.41 | 63.41 | https://jlcpcb.com/ | | Grant | |
| JLCPCB shipping Fee (UPS Worldwide Express Saver) | Shipping | 1 | 9.10 | 9.10 | https://jlcpcb.com/ | | Grant | |
| **Total** | | | | **109.37** | | | | |

## Schematics

<img width="925" height="534" alt="image" src="https://github.com/user-attachments/assets/bacdf7f5-8fb9-4fc3-966f-6c2831bae805" />

### Power Management
<img width="702" height="499" alt="image" src="https://github.com/user-attachments/assets/0f27591c-5982-40a9-9292-df1c672d44a8" />

### Microcontrollers
<img width="481" height="429" alt="image" src="https://github.com/user-attachments/assets/be18adb0-f7ba-4b75-950f-4b55a04158d5" />

### Peripherals
<img width="869" height="342" alt="image" src="https://github.com/user-attachments/assets/18a3c00b-29f2-48eb-b6e6-c2bf1503b584" />

## PCB
<img width="797" height="421" alt="image" src="https://github.com/user-attachments/assets/93c3534d-3f42-4434-a15e-efa07520eda5" />

### 3D Render
<img width="941" height="560" alt="image" src="https://github.com/user-attachments/assets/4af07d63-8f9c-4fde-833a-ea2f98dd286c" />

## CAD enclosure
<img width="653" height="350" alt="image" src="https://github.com/user-attachments/assets/be4dbcdf-7059-4c52-ac02-d82c62f2a53c" />

<img width="732" height="342" alt="image" src="https://github.com/user-attachments/assets/3d94e0a5-71c2-4418-b18b-36ce11ed14a1" />
