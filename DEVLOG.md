# Development Log — Bambu Maker Watch (JUNLAB'S PROJECT 01)

A build journal documenting the design, electronics prototyping, firmware development, and 3D printing process for the **Maker Watch Challenge**.

---

### 📅 Day 1 (Dec 5, 2026): UI Hardware Verification & Articulated Strap Prototyping

* **Live Hardware UI Test (240x240 IPS LCD + Arduino UNO):**
  * Wired the 1.3" 240x240 ST7789 IPS LCD to an Arduino UNO (`SPI_MODE3`) and verified the **Kinetic Bambu Lab Logo** watch face on physical hardware.
  * Confirmed the **8:20 signature boot pose**—the thick green hour hand and sleek minute hand cleanly slice across the bold white vertical pillars, forming the iconic Bambu Lab logo silhouette with crisp outer numbers (`12, 3, 6, 9`).
* **Firmware & Crown Logic Completion:**
  * Finalized the standalone firmware for **Seeed Studio XIAO ESP32-C3** + bare **EC11 rotary encoder** (zero Wi-Fi dependency for instant 8:20 boot).
  * Added intuitive mechanical crown controls: rotate immediately on boot to set time, short-press to start, short-press again to toggle backlight OFF/ON for all-day battery life, and long-press (1.5s) to re-adjust anytime.
* **Articulated Watch Strap CAD & Test Print (Fusion 360):**
  * Designed an **H-link style articulated watch strap** in Autodesk Fusion 360 instead of a basic single-piece band, giving the watch a mechanical, industrial aesthetic.
  * 3D printed the initial link segments and tested the pin hinge articulation and clearance—smooth movement confirmed!
* **Component Sourcing:**
  * Finalized the BOM and ordered XIAO ESP32-C3, bare EC11 encoder, 502030 200mAh LiPo battery, mini slide switch, and 30AWG silicone wire.

---

### 📅 Next Steps: Watch Case Modeling & Electronics Integration *(Upcoming)*
* [ ] Design the 3-layer stacked watch case (Bezel, Main Body, Backplate) and D-shaft crown cap in Fusion 360 to mate with the articulated strap lugs.
* [ ] Breadboard test with XIAO ESP32-C3 + EC11 rotary encoder once parts arrive.
* [ ] Solder 30AWG silicone wires, assemble the internal stack, and print final multi-color parts (Bambu Green / White / Matte Black).
* [ ] Film demo video and publish to MakerWorld for the **Maker Watch Challenge** & **Spotlight Award** (Deadline: Jan 10, 2027 UTC).
