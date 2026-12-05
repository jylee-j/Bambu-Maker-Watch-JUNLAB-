# Bambu Maker Watch — Kinetic Logo Edition (Analog-Digital Hybrid)

**JUNLAB'S PROJECT 01** — *A minimalist timepiece where the passing of time dynamically carves out the iconic Bambu Lab logo.*

Designed specifically for the **Maker Watch Challenge**, this watch blends the tactile charm of a traditional mechanical watch crown with a custom 3D-printed enclosure and a unique negative-space digital watch face.

> **Status:** Firmware & UI completed. Hardware enclosure STL/3MF files will be uploaded soon after final fitment testing.

---

### ✨ Key Design Highlights

* **Dynamic Bambu Lab Logo Watch Face:** 
  Set against Bambu Lab’s signature green (`#00AE42`), two bold white vertical pillars form the backdrop. Instead of conventional hands sitting on top, the **Bambu Green hour and minute hands slice across the white pillars using negative space**, continuously reshaping the geometric cuts as time moves.
* **Signature 8:20 Boot Pose:** 
  Right out of the box—with **zero Wi-Fi setup required**—the watch boots directly into **8:20**, aligning the thick hour hand and sleek minute hand across the white pillars to form the unmistakable Bambu Lab logo silhouette.
* **True Analog Crown Experience:** 
  Using a side-mounted rotary encoder as a mechanical crown, you set the time just like a classic analog watch—rotating the crown smoothly moves both the minute and hour hands in synchronized gear ratio.
* **Ultra-Low Power Screen Toggle:** 
  Designed for all-day wear on a tiny 200mAh LiPo battery. A single click turns the backlight off while keeping accurate time in the background; click again anytime to wake the display.

---

### 🎮 How to Operate (Crown Controls)

1. **Power ON (8:20 Boot Pose):** 
   Slide the side power switch ON. The screen wakes instantly at **8:20** with a small red indicator dot at the center, ready for time setting.
2. **Set the Time:** 
   **Rotate the crown** clockwise or counter-clockwise. The minute and hour hands move together smoothly to match your current time.
3. **Start the Watch:** 
   **Short-press the crown** once. The red dot disappears, locking in the time and starting normal 1-second clock operation.
4. **Screen ON / OFF (Battery Saver):** 
   During normal operation, **short-press the crown** to turn the display backlight OFF or ON.
5. **Re-adjust Time Anytime:** 
   **Long-press the crown for 1.5 seconds** to re-enter time-setting mode (red dot reappears).

---

### 🛠️ Bill of Materials (BOM)

| Component | Specification / Search Keyword | Qty | Notes |
| :--- | :--- | :---: | :--- |
| **Microcontroller** | **Seeed Studio XIAO ESP32C3** *(or XIAO ESP32S3)* | 1 | Un-soldered version recommended for slim profile |
| **Display** | **1.3" 240x240 ST7789 IPS LCD Module** | 1 | 7-Pin (GND, VCC, SCL, SDA, RES, DC, BLK), No CS pin (`SPI_MODE3`) |
| **Crown (Dial)** | **EC11 Rotary Encoder with Push Switch** | 1 | 5-Pin, 15mm D-shaft, bare component (no PCB module) |
| **Battery** | **3.7V 200mAh LiPo Battery (502030)** | 1 | 5.0 × 20 × 30 mm with built-in PCM protection (`502025` also fits) |
| **Power Switch** | **Mini Slide Switch SPDT (3-Pin)** | 1 | 1P2T, 3mm–4mm knob height (e.g., `SS-12D00G3` / `MSL-1C2P`) |
| **Wire** | **30AWG Flexible Silicone Wire** | ~1m | Stranded core (~0.8mm OD) for tight internal routing |

---

### 🔌 Wiring Diagram (XIAO ESP32C3)

| XIAO ESP32C3 Pin | Connected Component Pin | Function |
| :---: | :--- | :--- |
| **3V3** | LCD `VCC` | Display Power |
| **GND** | LCD `GND` + Encoder `GND` (Middle & Switch) | Common Ground |
| **D1** | LCD `RES` | Display Reset |
| **D2** | LCD `DC` | Data / Command |
| **D3** | LCD `BLK` | Backlight Control (Power Saving) |
| **D8** | LCD `SCL` | Hardware SPI Clock |
| **D10** | LCD `SDA` | Hardware SPI Data |
| **D4** | EC11 Encoder `CLK` (Pin A) | Crown Rotation |
| **D5** | EC11 Encoder `DT` (Pin B) | Crown Rotation |
| **D6** | EC11 Encoder `SW` (Push Pin) | Crown Click |
| **BAT+ (Back Pad)** | Slide Switch ➔ LiPo Battery `+` (Red) | Battery Power & USB-C Charging |
| **BAT- (Back Pad)** | LiPo Battery `-` (Black) | Battery Ground |

---

### 💻 Arduino IDE Setup

1. Install **ESP32 Board Package** via Arduino Boards Manager and select **`XIAO_ESP32C3`**.
2. Install the following libraries via Library Manager:
   * `Adafruit GFX Library`
   * `Adafruit ST7735 and ST7789 Library`
3. Open `firmware/Bambu_Maker_Watch.ino` and upload!
