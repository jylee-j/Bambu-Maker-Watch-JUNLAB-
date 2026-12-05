# Hardware Wiring & Assembly Guide (JUNLAB'S PROJECT 01)

This guide covers the exact pin-to-pin soldering map and internal layout for building the **Bambu Maker Watch — Kinetic Logo Edition**.

> **Note:** 3D printable `.stl` and `.3mf` enclosure files will be added to this `hardware/` folder once final fitment testing is completed.

---

### 1. Complete Pinout & Soldering Map

Use **30AWG flexible silicone wire** for all internal connections to save space inside the watch case.

#### A. 1.3" 240x240 ST7789 IPS LCD ➔ Seeed Studio XIAO ESP32-C3

| LCD Pin | XIAO ESP32-C3 Pin | Description |
| :--- | :---: | :--- |
| **GND** | **GND** | Common Ground |
| **VCC** | **3V3** | 3.3V Power Input |
| **SCL** | **D8** | Hardware SPI Clock (SCK) |
| **SDA** | **D10** | Hardware SPI Data (MOSI) |
| **RES** | **D1** | Display Reset |
| **DC** | **D2** | Data / Command |
| **BLK** | **D3** | Backlight Control (Enables screen OFF power-saving mode) |

---

#### B. EC11 Rotary Encoder (Bare 5-Pin) ➔ Seeed Studio XIAO ESP32-C3
Looking at the EC11 encoder from the **bottom (pin side)** with the **3-pin row on top** and **2-pin row on bottom**:

* **Top Row (3 Pins — Rotation):**
  * **Left Pin (A / CLK)** ➔ XIAO **`D4`**
  * **Middle Pin (C / GND)** ➔ XIAO **`GND`**
  * **Right Pin (B / DT)** ➔ XIAO **`D5`**
* **Bottom Row (2 Pins — Push Switch):**
  * **Pin 1 (SW)** ➔ XIAO **`D6`**
  * **Pin 2 (GND)** ➔ XIAO **`GND`** *(can be bridged directly to the middle GND pin above)*

---

#### C. LiPo Battery & Slide Switch ➔ XIAO ESP32-C3 (Back Pads)
On the **bottom side** of the XIAO ESP32-C3 board (opposite the USB-C port), locate the gold **`BAT+`** and **`BAT-`** soldering pads:

* **LiPo Battery `-` (Black Wire)** ➔ Solder directly to XIAO **`BAT-`** pad.
* **LiPo Battery `+` (Red Wire)** ➔ Solder to **Middle Pin** of the Mini Slide Switch (`MSL-1C2P` / `SS-12D00G3`).
* **Mini Slide Switch (Either Side Pin)** ➔ Solder to XIAO **`BAT+`** pad *(leave the remaining outer pin unconnected)*.

> **Charging:** When the slide switch is turned ON, plugging a USB-C cable into the XIAO ESP32-C3 will automatically charge the LiPo battery via the built-in charging circuit.

---

### 2. Internal Stacking Order (Top to Bottom)

To keep the watch slim (~13–14mm total thickness), stack the components in three layers:

1. **Top Layer:** 1.3" 240x240 LCD module (de-solder the pre-installed header pins and solder 30AWG wires flat against the PCB).
2. **Middle Layer:** 3.7V 200mAh LiPo battery (`502030`, 5.0 × 20 × 30 mm) separated from the LCD back by a 0.8mm 3D-printed isolator tray. Side-mounted EC11 encoder (3 o'clock) and slide switch (4 o'clock).
3. **Bottom Layer:** Seeed Studio XIAO ESP32-C3 positioned with its USB-C port aligned to the left (9 o'clock) or bottom (6 o'clock) case wall for external charging.
