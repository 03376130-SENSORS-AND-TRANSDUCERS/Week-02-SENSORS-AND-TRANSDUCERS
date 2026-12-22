---
title: "03376130 Lab 01B (Software Track): ESP-IDF Setup, Bring-up & Compiler/Linker Forensics (RGB LED GPIO8)"
course_code: "03376130"
week: 2
lab_number: "Lab 01B"
session_date: "2026-12-23"
duration_minutes: 60
status: "ready"
created: 2026-12-21
updated: 2026-12-22
tags:
  - teaching/2569-02
  - 03376130
  - week-02
  - lab-sheet
  - esp-idf
  - esp32-c6
  - rgb-led
  - debugging
---

# ปฏิบัติการฝั่ง Software (Lab 01B) -- ESP-IDF Setup, Bring-up & Compiler Forensics (RGB LED `GPIO8`)

**รายวิชา** 03376130 เซ็นเซอร์และทรานสดิวเซอร์ (Sensors and Transducers) — ยกไปใช้ในคาบถัดไป (Software Track ก่อนเริ่ม Lab 02 ADC)  
**เอกสารอ่านประกอบ** [[2026-12-23-GUIDE-ESP-IDF-Setup-and-ESP32C6-Bringup|🛠️ คู่มือติดตั้ง ESP-IDF & ESP32-C6 Bring-up]]  
**เวลาแนะนำ** 60 นาที *(Part 0: Setup & Bring-up 30 นาที · ตอนที่ 1–3: 2-Stage Debugging 25 นาที · วิเคราะห์ผล 5 นาที)*  
**ชื่อ–สกุล** `....................................................` **รหัสนักศึกษา** `..........................` **กลุ่มที่** `......`

---

## 1. เป้าหมายและกติกาสำคัญ (Objectives & Anti-Blind-AI Rule)

1. ติดตั้งและทดสอบสภาพแวดล้อมพัฒนา **ESP-IDF (v5.x)** ร่วมกับบอร์ด **ESP32-C6 SuperMini** (`set-target esp32c6`, `build`, `flash`, `monitor`) จนทำงานได้จริง
2. ฝึกทักษะ **การอ่านโค้ดด้วยสายตา (Visual Code Review)** เพื่อหาข้อผิดพลาดก่อนพึ่งพา Compiler
3. เข้าใจลำดับการทำงานของ **Preprocessor → Compiler → Linker** ผ่านข้อความ Error จริงของ ESP-IDF
4. แก้ไขโค้ด `firmware/lab01b_rgb_led/main/main.c` ให้ผ่านและสั่ง **RGB LED (`GPIO8`)** เปลี่ยนสีได้จริง

> **กติกาการตรวจ `git diff` (สำคัญมาก)**
> - **ห้ามก๊อปไฟล์ `main.c` ทั้งไฟล์ไปให้ AI แก้รวดเดียว** — ให้แก้เฉพาะจุดที่ผิด (รักษาคอมเมนต์ภาษาไทย ชื่อตัวแปร `num_count` และโครงสร้างเดิมไว้)
> - เมื่อตรวจ `git diff firmware/lab01b_rgb_led/main/main.c` การแก้ Bug ทั้ง 4 จุดควรเปลี่ยนเพียง **ไม่เกิน 5–8 บรรทัด** (หากแก้ยกไฟล์หรือเปลี่ยนชื่อตัวแปร/คอมเมนต์เป็นภาษาอังกฤษทั้งหมด จะถือว่าไม่ผ่านเกณฑ์)

---

## 2. ขั้นตอนปฏิบัติการ (Setup & 2-Stage Debugging)

### ตอนที่ 0 ESP-IDF Setup & ESP32-C6 Bring-up *(เวลา 30 นาที)*
> **ขั้นตอนละเอียดและตารางแก้ปัญหา** ดูใน [[2026-12-23-GUIDE-ESP-IDF-Setup-and-ESP32C6-Bringup|คู่มือติดตั้ง ESP-IDF & ESP32-C6 Bring-up]]

1. เสียบสาย USB-C (แบบส่งข้อมูลได้) เข้าบอร์ด **ESP32-C6 SuperMini** → เปิด **Device Manager** จดหมายเลขพอร์ต `COM__` `..........`
2. เปิดโปรเจกต์เริ่มต้น **`firmware/lab01_hello_banner`** ในโฟลเดอร์ Repo (หรือคัดลอก `get-started/hello_world` แล้วเพิ่ม `lab_banner.h`) → แก้ไข `STUDENT_ID` และ `STUDENT_NAME` (ภาษาอังกฤษ) ในไฟล์ `main/lab_banner.h`
3. รันคำสั่งตั้ง Target และ Build
   ```powershell
   idf.py set-target esp32c6
   idf.py build
   ```
4. แฟลชและเปิด Monitor (`Ctrl+]` เพื่อออก — หากขึ้น `Failed to connect` ให้กด `BOOT` ค้าง → กดปล่อย `RST` → ปล่อย `BOOT` แล้วแฟลชใหม่)
   ```powershell
   idf.py -p COM__ flash monitor
   ```
5. **Checkpoint 0** แคปภาพหน้าจอ Serial Monitor ที่แสดง **ใบปะหน้า (`Student`, `Built`, `Board ID`)** คู่กับ `Hello world!` และ `This is esp32c6 chip...` เก็บเข้าโฟลเดอร์ `images/` (เช่น `images/67030000-lab01b-banner.png`)
   - *Board ID (MAC ที่อ่านได้จาก Monitor)* `....................` · *ไฟล์ภาพ* `images/....................`

---

### ตอนที่ 1 ประเมินด้วยการอ่านด้วยสายตา *(เวลา 5 นาที — ยังไม่ต้องเปิดโปรเจกต์/ห้ามรัน `idf.py build` ก่อน!)*
อ่านโค้ด `firmware/lab01b_rgb_led/main/main.c` ด้านล่างตั้งแต่บรรทัดแรกจนจบ แล้วบันทึกจุดที่สงสัยว่าผิดลงในตาราง **ก่อนเปิดโปรเจกต์หรือสั่ง Build จริง**

```c
#include <stdio>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "led_strip.h"
#include "lab_banner.h"

#define RGB_LED_GPIO  8

typedef struct {
    const char *name;
    uint8_t r;
    uint8_t g;
    uint8_t b;
} rgb_color_t;

// ความสว่างระดับ 0–32 (พอดีตา ไม่แยงตาในห้องแล็บ)
static const rgb_color_t COLORS[] = {
    { "RED",     32,  0,  0 },
    { "GREEN",    0, 32,  0 },
    { "BLUE",     0,  0, 32 },
    { "YELLOW",  24, 24,  0 },
    { "CYAN",     0, 24, 24 },
    { "MAGENTA", 24,  0, 24 },
    { "WHITE",   16, 16, 16 },
    { "OFF",      0,  0,  0 },
};

static led_strip_handle_t configure_rgb_led(void)
{
    led_strip_handle_t strip = NULL;
    led_strip_config_t strip_config = {
        .strip_gpio_num = RGB_LED_GPIO,
        .max_leds = 1,
    };
    led_strip_rmt_config_t rmt_config = {
        .resolution_hz = 10 * 1000 * 1000, // 10 MHz
        .flags.with_dma = false,
    };
    ESP_ERROR_CHECK(led_strip_new_rmt_device(&strip_config, &rmt_config, &strip));
    ESP_ERROR_CHECK(led_strip_clear(strip));
    return strip;
}

void App_Main(void)
{
    print_lab_banner();

    led_strip_handle_t strip = configure_rgb_led();
    const int num_colors = sizeof(COLORS) / sizeof(COLORS[0]);
    int num_count = 0;

    while (1) {
        const rgb_color_t *c = &COLORS[num_count];
        ESP_ERROR_CHECK(led_strip_set_pixel(strip, 0, c->r, c->g, c->b));
        ESP_ERROR_CHECK(led_strip_refresh(strip));

        printf("[GPIO%d] Color: %-7s (R=%3u, G=%3u, B=%3u)\n",
               RGB_LED_GPIO, c->name, c->r, c->g, c->b);

        num-count = (num_count + 1) % num_colors;
        vTaskDelay(pdMS_TO_TICKS(500));
}
```

| จุดที่พบ | บรรทัดที่ (โดยประมาณ) | โค้ดที่ผิด (ที่เห็นด้วยตา) | คาดว่าจะพังในขั้นไหน? *(Preprocessor / Compiler / Linker)* |
| :---: | :---: | :--- | :--- |
| **1** | | | |
| **2** | | | |
| **3** | | | |
| **4** | | | |

---

### ตอนที่ 2 รัน `idf.py build` และจับ Error ทีละด่าน *(เวลา 10 นาที)*
1. เปิด Terminal ในโฟลเดอร์ `firmware/lab01b_rgb_led` แล้วรัน
   ```powershell
   idf.py set-target esp32c6
   idf.py build
   ```
2. **สังเกต Error แรกที่โผล่ออกมา** → จดบันทึกข้อความ Error บรรทัดสำคัญลงในตารางด้านล่าง → **แก้เฉพาะ Bug ตัวนั้น 1 จุด** → แล้วรัน `idf.py build` ซ้ำ เพื่อดูว่า Bug ตัวถัดไปโผล่ขึ้นมาอย่างไร (ทำซ้ำจน Build ผ่าน 100%)

| รอบที่ Build | Error จริงจาก Terminal (ก๊อปเฉพาะบรรทัด `error:` / `undefined reference`) | ขั้นตอนที่พัง *(Preprocessor / Compiler / Linker)* | แก้ไขเป็นอย่างไร |
| :---: | :--- | :---: | :--- |
| **รอบ 1** | | | |
| **รอบ 2** | | | |
| **รอบ 3** | | | |
| **รอบ 4** | | | |

---

### ตอนที่ 3 เพิ่มสีประจำตัว & แฟลชลงบอร์ดจริง *(เวลา 10 นาที)*
1. เปิด `main/lab_banner.h` แล้วแก้ไข `STUDENT_ID` และ `STUDENT_NAME` (ภาษาอังกฤษ)
2. ใน `main/main.c` เพิ่มสีใหม่หรือปรับค่าสีใน `COLORS[]` อย่างน้อย **1 สี** (แนะนำความสว่าง `0–32` เพื่อถนอมสายตา)
3. แฟลชและเปิด Monitor
   ```powershell
   idf.py -p COM__ flash monitor
   ```
4. แคปภาพหน้าจอ Serial Monitor ที่มี **ใบปะหน้า 4 รายการ** คู่กับ Log `[GPIO8] Color ...` เก็บใน `images/`
   - **Board ID (MAC จาก Monitor)** `....................` · **ไฟล์ภาพ** `images/....................`

---

## 3. คำถามวิเคราะห์ผล (Analytical Check — 5 นาที)

1. **เหตุใดใน Build รอบที่ 1 จึงยังไม่เห็น Error ของ `App_Main`?** *(ทั้งที่ `App_Main` ก็ผิดอยู่แล้วตั้งแต่ต้น)*
   > *คำตอบ* `..................................................................................................................`
2. **Error ของ `App_Main` เกิดขึ้นที่ขั้นตอนใด (Preprocessor / Compiler / Linker) และสังเกตได้จากคำว่าอะไรใน Terminal?**
   > *คำตอบ* `..................................................................................................................`
3. **ทำไม `num-count` จึงไม่ขึ้น Error ว่า "ห้ามใช้เครื่องหมายขีดกลางในชื่อตัวแปร" แต่กลับฟ้องเรื่องตัวแปรที่ไม่ได้ประกาศแทน?**
   > *คำตอบ* `..................................................................................................................`
