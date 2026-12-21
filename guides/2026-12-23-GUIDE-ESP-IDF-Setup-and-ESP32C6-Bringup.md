---
title: "คู่มือติดตั้ง ESP-IDF และทดสอบบอร์ด ESP32-C6 SuperMini (Bring-up Guide)"
course_code: "03376130"
week: 2
type: "student-guide"
created: 2026-12-19
updated: 2026-12-21
tags:
  - teaching/2569-02
  - 03376130
  - week-02
  - esp-idf
  - esp32-c6
  - guide
---

# 🛠️ คู่มือติดตั้ง ESP-IDF และทดสอบบอร์ด ESP32-C6 SuperMini

**รายวิชา:** 03376130 เซ็นเซอร์และทรานสดิวเซอร์ (Sensors and Transducers) — สัปดาห์ที่ 2 (วันพุธที่ 23 ธันวาคม 2569)  
**เป้าหมาย:** ติดตั้งเครื่องมือพัฒนา **ESP-IDF `v5.4`** (เฉพาะชิป `esp32c6`) บน **Windows และ macOS** ให้พร้อมใช้งาน และทดสอบ Compile / Flash / Monitor โปรแกรมแรกบนบอร์ด **ESP32-C6 SuperMini**

---

## 1. รู้จักบอร์ด ESP32-C6 SuperMini ก่อนเสียบสาย

| จุดสำคัญ | รายละเอียด | ข้อควรระวังหน้างาน |
| :--- | :--- | :--- |
| **ชิปประมวลผล** | `ESP32-C6` (32-bit RISC-V @ 160 MHz, Wi-Fi 6 / BLE 5) | ต้องตั้ง Target เป็น **`esp32c6`** เสมอ |
| **พอร์ต USB-C** | ใช้ **USB Serial/JTAG ในตัวชิป** (ไม่ต้องลงไดรเวอร์ CH340/CP2102) | ใช้สาย USB-C **แบบส่งข้อมูลได้** (ไม่ใช่สายชาร์จอย่างเดียว) |
| **แรงดันไฟเลี้ยง & GPIO** | ลอจิก **`3.3 V`** (ขา `5V` รับ/จ่ายไฟจาก USB เท่านั้น) | **ห้ามต่อแรงดัน > `3.3 V` เข้าขา GPIO/ADC เด็ดขาด!** |
| **ไฟ LED บนบอร์ด** | RGB LED (**WS2812 / NeoPixel**) ต่ออยู่ที่ **`GPIO8`** | ใช้ทดสอบ Blink ผ่าน RMT / `led_strip` |
| **ปุ่มกดบนบอร์ด** | ปุ่ม **`BOOT`** (`GPIO9`) และปุ่ม **`RST`** (Reset) | ใช้เข้า Download Mode เมื่อแฟลชไม่เข้า |

---

## 2. วิธีติดตั้ง ESP-IDF `v5.4` (แนะนำวิธีที่ 1: EIM CLI)

> 💡 **เคล็ดลับประหยัดเวลาและพื้นที่ดิสก์:** ควรติดตั้งล่วงหน้าก่อนเข้าห้องแล็บ การลงผ่าน **EIM CLI** โดยระบุเฉพาะ `-t esp32c6` จะโหลดเฉพาะ Toolchain ฝั่ง RISC-V ใช้พื้นที่เพียง ~**2 GB** (แทนที่จะเป็น 5–8 GB) และได้เวอร์ชัน **`v5.4`** ตรงกันทั้งห้องเรียนทั้งฝั่ง Windows และ macOS

### วิธีที่ 1: ติดตั้งผ่าน EIM CLI *(แนะนำ — เร็ว เบา และใช้คำสั่งเดียวกันทั้ง Windows / macOS)*

#### 🪟 สำหรับ Windows (PowerShell)
1. เปิด **PowerShell** (หรือ Windows Terminal) แล้วติดตั้งตัวจัดการ `eim`:
   ```powershell
   winget install Espressif.EIM-CLI
   ```
2. **ปิดแล้วเปิด PowerShell ใหม่ 1 ครั้ง** เพื่อให้รู้จักคำสั่ง `eim` จากนั้นสั่งติดตั้ง ESP-IDF `v5.4` เฉพาะชิป `esp32c6`:
   ```powershell
   eim install -i v5.4 -t esp32c6 -n true
   ```
   *(ใส่ `-n true` เพื่อรันแบบ Non-interactive ไม่ต้องคอยกด Enter ยืนยันระหว่างติดตั้ง — รอจนติดตั้งเสร็จ ระบบจะติดตั้ง ESP-IDF ไว้ที่ `C:\esp\v5.4\esp-idf` และสร้างสคริปต์เปิดสภาพแวดล้อมไว้ที่ `C:\Espressif\tools\Microsoft.v5.4.PowerShell_profile.ps1`)*
3. **เปิดใช้งานสิทธิ์รันสคริปต์ PowerShell และตั้ง Auto-load (ทำครั้งเดียวจบ):**
   เพื่อให้เปิด PowerShell ใหม่เมื่อไหร่ก็พิมพ์ `idf.py` ได้ทันทีโดยไม่ต้องโหลดสภาพแวดล้อมซ้ำทุกครั้ง:
   ```powershell
   # อนุญาตให้รันสคริปต์ .ps1 (หากระบบถามยืนยัน พิมพ์ Y แล้วกด Enter)
   Set-ExecutionPolicy -Scope CurrentUser RemoteSigned

   # เพิ่มคำสั่งโหลด ESP-IDF v5.4 อัตโนมัติลงใน PowerShell Profile
   New-Item -Path $PROFILE -ItemType File -Force | Out-Null
   Add-Content $PROFILE "`n. C:\Espressif\tools\Microsoft.v5.4.PowerShell_profile.ps1"
   ```
4. **ปิดแล้วเปิด PowerShell ใหม่ 1 ครั้ง** แล้วทดสอบว่าพร้อมใช้งาน:
   ```powershell
   idf.py --version
   ```
   *(หมายเหตุ: ตอนเปิด PowerShell ใหม่จะหน่วงขึ้น ~1–2 วินาทีขณะโหลดเครื่องมือ หากต้องการปิดสภาพแวดล้อม ESP-IDF ชั่วคราวในหน้าต่างนั้น ให้รัน `. C:\Espressif\tools\Microsoft.v5.4.PowerShell_deactivate.ps1`)*

#### 🍎 สำหรับ macOS (Terminal)
1. ติดตั้งเครื่องมือพื้นฐานผ่าน **Homebrew** (หากยังไม่มี Xcode Command Line Tools ให้รัน `xcode-select --install` ก่อน):
   ```bash
   brew install libgcrypt glib pixman sdl2 libslirp dfu-util cmake python
   ```
2. ติดตั้ง `eim` และลง ESP-IDF `v5.4` เฉพาะชิป `esp32c6` (คำสั่งเดียวกันกับ Windows):
   ```bash
   brew tap espressif/eim
   brew install eim
   eim install -i v5.4 -t esp32c6 -n true
   ```
   *(ใส่ `-n true` เพื่อรันแบบ Non-interactive ไม่ต้องกดยืนยันซ้ำ — ระบบจะสร้างสคริปต์เปิดสภาพแวดล้อมไว้ที่ `~/.espressif/tools/activate_idf_v5.4.sh`)*
3. **ตั้ง Auto-load ลงใน `~/.zshrc` (ทำครั้งเดียวจบ)** แล้วทดสอบ:
   ```bash
   echo 'source "$HOME/.espressif/tools/activate_idf_v5.4.sh"' >> ~/.zshrc
   source ~/.zshrc
   idf.py --version
   ```

---

### วิธีที่ 2: ติดตั้งผ่าน VS Code + ESP-IDF Extension *(ทางเลือกแบบ GUI)*
1. ติดตั้ง **Visual Studio Code** (และ **Git for Windows** หากใช้ Windows)
2. เปิด VS Code → แท็บ **Extensions** (`Ctrl+Shift+X` / `Cmd+Shift+X`) → ค้นหา **`ESP-IDF`** (โดย *Espressif Systems*) แล้วกด **Install**
3. กด `Ctrl+Shift+P` (`Cmd+Shift+P` บน Mac) → พิมพ์ **`ESP-IDF: Configure ESP-IDF Extension`**
   - หากลงผ่าน **วิธีที่ 1 (`eim`)** ไว้แล้ว สามารถเลือก **Use Existing Setup** เพื่อชี้มาใช้ `v5.4` ที่ลงไว้ได้ทันทีโดยไม่ต้องโหลดซ้ำ
   - หากยังไม่ได้ลง ให้เลือก **Express** → เลือกเวอร์ชัน **`v5.4`** → วางใน Path สั้น ๆ ไม่มีเว้นวรรค/ภาษาไทย (เช่น `C:\Espressif\`) แล้วรอจนขึ้น **`All settings have been configured`**

---

## 3. ทดสอบ Bring-up บอร์ด ESP32-C6 (`hello_world`)

### ขั้นที่ 1: ตรวจสอบพอร์ต USB-C ของบอร์ด
เสียบสาย USB-C เข้ากับบอร์ด **ESP32-C6 SuperMini** และคอมพิวเตอร์:
- **Windows:** เปิด **Device Manager** → ดูหัวข้อ **Ports (COM & LPT)** → จดหมายเลขพอร์ต เช่น **`USB JTAG/serial debug unit (COM5)`**
- **macOS:** เปิด Terminal แล้วรัน:
  ```bash
  ls /dev/cu.usbmodem*
  ```
  จะได้ชื่อพอร์ตในรูปแบบ **`/dev/cu.usbmodem1101`** (ตัวเลขอาจต่างกันในแต่ละเครื่อง)

### ขั้นที่ 2: สร้างโปรเจกต์ `hello_world` และคอมไพล์

> 💡 หากทำ **Auto-load** ในหัวข้อ 2 เรียบร้อยแล้ว สามารถเปิด Terminal แล้วรันคำสั่งด้านล่างได้ทันที (หากไม่ได้ตั้ง Auto-load ให้รัน `. C:\Espressif\tools\Microsoft.v5.4.PowerShell_profile.ps1` บน Windows หรือ `source "$HOME/.espressif/tools/activate_idf_v5.4.sh"` บน macOS ก่อน)

#### 🪟 สำหรับ Windows (PowerShell)
```powershell
# 1) คัดลอกตัวอย่าง hello_world มาไว้ในโฟลเดอร์งาน (Path ภาษาอังกฤษล้วน ไม่มีเว้นวรรค)
mkdir C:\esp_projects -Force | Out-Null
Copy-Item -Recurse "$env:IDF_PATH\examples\get-started\hello_world" C:\esp_projects\hello_world
cd C:\esp_projects\hello_world

# 2) ตั้งค่าชิปเป้าหมายเป็น esp32c6 (ทำครั้งเดียวต่อโปรเจกต์) แล้วคอมไพล์
idf.py set-target esp32c6
idf.py build
```

#### 🍎 สำหรับ macOS (Terminal / zsh)
```bash
# 1) คัดลอกตัวอย่าง hello_world มาไว้ในโฟลเดอร์งาน
mkdir -p ~/esp_projects
cp -r "$IDF_PATH/examples/get-started/hello_world" ~/esp_projects/hello_world
cd ~/esp_projects/hello_world

# 2) ตั้งค่าชิปเป้าหมายเป็น esp32c6 (ทำครั้งเดียวต่อโปรเจกต์) แล้วคอมไพล์
idf.py set-target esp32c6
idf.py build
```

> 💡 **ทิป:** หากใช้ **VS Code** แทน CLI สามารถกด `Ctrl+Shift+P` (`Cmd+Shift+P`) → **`ESP-IDF: Show Examples Projects`** → เลือก `get-started/hello_world` แล้วสั่ง Build/Flash จากแถบด้านล่างได้เช่นกัน

### ขั้นที่ 3: แฟลชลงบอร์ดและดูผล (`Flash & Monitor`)
- **Windows:** *(เปลี่ยน `COM5` เป็นพอร์ตของเครื่องคุณ)*
  ```powershell
  idf.py -p COM5 flash monitor
  ```
- **macOS:** *(เปลี่ยนชื่อพอร์ตตามผลจาก `ls /dev/cu.usbmodem*`)*
  ```bash
  idf.py -p /dev/cu.usbmodem1101 flash monitor
  ```
- **ผลลัพธ์ที่ต้องเห็นบนหน้าจอ Monitor:**
  ```text
  Hello world!
  This is esp32c6 chip with 1 CPU core(s), WiFi/BLE/Zigbee/Thread...
  Minimum free heap size: ... bytes
  Restarting in 10 seconds...
  ```
- **วิธีออกจากหน้าจอ Monitor:** กด **`Ctrl + ]`** (บน Mac ใช้ **`Control + ]`**)

---

## 4. ตารางแก้ปัญหาเฉพาะหน้า (Troubleshooting)

| อาการที่พบ | สาเหตุที่เป็นไปได้ | วิธีแก้ไขทันที |
| :--- | :--- | :--- |
| **`running scripts is disabled on this system`** *(Windows)* | PowerShell ยังไม่อนุญาตให้รันไฟล์ `.ps1` (บล็อกทั้ง `$PROFILE` และสคริปต์ ESP-IDF) | รัน `Set-ExecutionPolicy -Scope CurrentUser RemoteSigned` ใน PowerShell แล้วตอบ `Y` จากนั้นปิด-เปิดใหม่ |
| **พิมพ์ `eim` แล้วไม่เจอคำสั่ง** *(Windows)* | ยังไม่ได้รีสตาร์ต Terminal หลังลงผ่าน `winget` | ปิดหน้าต่าง PowerShell แล้วเปิดใหม่ 1 ครั้ง |
| **พิมพ์ `idf.py` แล้วขึ้น `not recognized`** | ยังไม่ได้โหลดสภาพแวดล้อม ESP-IDF เข้าหน้าต่าง Terminal ปัจจุบัน | ตั้ง Auto-load ตามหัวข้อ 2 แล้วเปิด Terminal ใหม่ (หรือรัน `. C:\Espressif\tools\Microsoft.v5.4.PowerShell_profile.ps1` ด้วยมือ — ต้องมีจุด `.` เว้นวรรคข้างหน้า) |
| **Terminal ใน VS Code ค้างจอว่าง มีแต่เคอร์เซอร์ / พิมพ์ `exit` ไม่ออก** *(Windows)* | ระบบ Terminal หลังบ้าน (`ptyHost` / Persistent Session) ใน IDE ค้าง หรือ GPU Rendering มีปัญหา | 1) ไปที่ Settings (`Ctrl+,`) เอาติ๊ก `terminal.integrated.enablePersistentSessions` ออก → สั่ง `Terminal: Kill All Terminals` → **ปิด-เปิด VS Code ใหม่ให้สนิท**<br>2) หากยังค้าง ลองตั้ง `terminal.integrated.gpuAcceleration` เป็น `off` หรือเปิด **Windows Terminal / PowerShell ข้างนอก** แทนได้ทันที |
| **ไม่ขึ้น `COMx` หรือ `/dev/cu.usbmodem*`** | ใช้สายชาร์จที่ไม่มีสาย Data / เสียบไม่แน่น | เปลี่ยนสาย USB-C เส้นใหม่ที่ส่งข้อมูลได้ หรือลองเปลี่ยนพอร์ต USB |
| **`Failed to connect to ESP32-C6`** | โค้ดเดิมในบอร์ดรันค้างหรือบังพอร์ต USB | กดปุ่ม **`BOOT` ค้างไว้** → กดปล่อยปุ่ม **`RST`** → แล้วค่อยปล่อย **`BOOT`** จากนั้นรัน `idf.py flash` ใหม่ |
| **`Access is denied` / `Port is busy`** | เปิด Serial Monitor ค้างไว้อีกหน้าต่างหนึ่ง | ปิด Monitor เดิม (`Ctrl+]`) หรือปิดโปรแกรม Serial อื่นก่อนแฟลช |
| **Build พังเพราะ Path** | ชื่อโฟลเดอร์โปรเจกต์มีภาษาไทยหรือเว้นวรรค | ย้ายโปรเจกต์ไปวางใน Path ภาษาอังกฤษล้วนที่ไม่มีเว้นวรรค เช่น `C:\esp_projects\` หรือ `~/esp_projects/` |
| **แฟลชผ่านแต่จอ Monitor ว่างเปล่า** | วงจร USB CDC ยังไม่รีเซ็ตหลังแฟลช | กดปุ่ม **`RST`** บนบอร์ด 1 ครั้งขณะเปิดหน้าจอ Monitor |

---

## ✅ เช็กลิสต์ก่อนเข้าสู่ Lab 01 (Part A–C)
- [ ] ติดตั้ง ESP-IDF `v5.4` (`esp32c6`) และโหลดสภาพแวดล้อมจนรัน `idf.py --version` ได้แล้ว
- [ ] เช็กพอร์ต `COMx` (Windows) หรือ `/dev/cu.usbmodem*` (macOS) เจอพอร์ตของ `ESP32-C6` แล้ว
- [ ] รัน `idf.py set-target esp32c6` และ `idf.py build` ผ่านโดยไม่มี Error
- [ ] แฟลช `hello_world` และเห็นข้อความ `This is esp32c6 chip...` บน Serial Monitor แล้ว *(พร้อมแคปภาพหน้าจอเป็นหลักฐาน)*
