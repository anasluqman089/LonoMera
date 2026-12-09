# LonoMera

_Hello everyone!_

LonoMera is a small size camera that is inspired by the Kodak Charmera. It uses a XIAO ESP32 S3 Plus module and a bare Ov2640 camera with M12 lens

When unplugged, it works as an instant camera saving 2MP JPEGs to an internal microSD card. When plugged into any computer or phone via USB-C, it automatically switches into a flash drive so you can browse and export your photos without removing the SD card or installing drivers.

---

## Features

* **Dual-Mode Operation (Auto-Switching):**
  * **Camera Mode (Battery Power):** Boots instantly into standby, snapping `1600×1200` (2MP) warm-toned JPEGs to `/DCIM/IMG_XXXX.JPG` on each press of the side-mounted shutter button.
  * **USB-C Pen Drive Mode (PC Connected):** Hardware `VBUS` voltage sensing automatically unmounts local SD access and exposes the microSD card as a standard USB flash drive (`KODAK CHARMERA`) over native USB-OTG.
* **Authentic M12 Glass Optics:** Uses a bare 24-pin OV2640 sensor paired with an adjustable **M12 (S-Mount) glass lens** with a 650nm IR-cut filter for crisp, early-2000s digicam aesthetics.
* **Custom 4-Layer Carrier PCB:** Single-sided top assembly (`F.Cu`) for clean fabrication, dedicated internal `GND` and `+3V3` planes, dual onboard LDOs (`2.8V` analog and `1.2V` core) for clean noise-free sensor power, and dedicated `VBAT`/`GND` solder pads for a 3.7V LiPo pouch cell.
* **Tactile & Visual Feedback:**
  * Sideways edge-actuated shutter switch (`Alps SKRTLAE010`) positioned for natural index-finger operation.
  * Addressable **WS2812B RGB status LED** indicating camera status at a glance:
    * **Solid Green:** Ready to shoot
    * **White Flash:** Photo captured & saved
    * **Solid Purple:** USB-C Pen Drive Mode active
    * **Blinking Red / Orange:** microSD or camera initialization error
* **Custom 3D-Printed Enclosure:** Compact `89.7mm × 40.2mm` retro shell featuring an isolated `20mm × 33.2mm` LiPo battery bay, M2 heat-set insert standoffs, and an exposed notched M12 barrel for manual focus calibration.

---

## Hardware Pinout (`XIAO ESP32-S3 Plus`)

| XIAO Pin | ESP32-S3 GPIO | Function | Connection |
| :--- | :---: | :--- | :--- |
| **`D0`** | `GPIO1` | Shutter Button | Sideways switch `SW3` to `GND` (internal pull-up) |
| **`D1`–`D7`** | `GPIO2`–`GPIO6`, `43`, `44` | Camera Data (`Y2`–`Y8`) | 24-pin OV2640 FPC (`J4`) |
| **`D8`** | `GPIO7` | microSD `DAT0` (`MISO`) | Hirose `DM3D-SF` Pin 7 (`10kΩ` pull-up) |
| **`D9`** | `GPIO8` | microSD `CLK` (`SCK`) | Hirose `DM3D-SF` Pin 5 |
| **`D10`** | `GPIO9` | `Mode` (`VBUS` Sense) | `10kΩ` / `20kΩ` voltage divider from `VBUS` |
| **`D11`** | `GPIO10` | RGB Status LED | `WS2812B` `DIN` (`D3`) |
| **`D12`–`D16`** | `GPIO11`–`GPIO13`, `38`, `39` | Camera Sync, Clocks & `Y9` | `VSYNC`, `HREF`, `PCLK`, `XCLK`, `Y9` |
| **`D17`** | `GPIO40` | microSD `CMD` (`MOSI`) | Hirose `DM3D-SF` Pin 3 (`10kΩ` pull-up) |
| **`D18`–`D19`** | `GPIO41`, `GPIO42` | Camera I2C (`SCL` / `SDA`) | `SIOC` / `SIOD` (`4.7kΩ` pull-ups) |

## Build & Firmware Setup

1. **PCB Assembly:**
   * Order the 4-layer carrier PCB (`F.Cu` Signal, `In1.Cu` `GND`, `In2.Cu` `+3V3`, `B.Cu` Signal) with single-sided top SMT assembly.
   * Hand-solder `D3` (`WS2812B`) on the bottom side, reflow/solder the `XIAO ESP32-S3 Plus` (`U6`) onto its castellated pads, and solder your LiPo battery leads (`+` / `-`) to `TP1` (`VBAT`) and `TP2` (`GND`).
   * Insert a **FAT32-formatted microSD card** into `J3` and latch the 24-pin OV2640 flex cable into `J4`.
2. **Flashing the Firmware (Arduino IDE):**
   * Install the `esp32` board package (v3.x) and `Adafruit NeoPixel` library.
   * Select **Board:** `XIAO_ESP32S3`, **USB CDC On Boot:** `Disabled`, **USB Mode:** `USB-OTG (TinyUSB)`, **PSRAM:** `OPI PSRAM`, **Flash Size:** `16MB (128Mb)`.
   * Hold the **BOOT** button on the XIAO while plugging in USB-C, then click **Upload**.
3. **Focus Calibration:**
   * Twist the notched M12 lens barrel until objects at ~1.5 meters appear sharp in test captures, then secure the lens threads with a tiny drop of clear nail polish or threadlocker before closing the 3D-printed shell.
