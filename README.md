# 03376130 Sensors and Transducers — Week 02 (2569.02)

> **หัวข้อประจำสัปดาห์:** บทที่ 2 วิทยาการการวัดและคุณลักษณะเซนเซอร์ (Metrology & Sensor Characteristics) + **ESP32-C6 Bring-up & Voltage Divider Lab 01**  
> **วันสอน:** วันพุธที่ 23 ธันวาคม 2569

---

## 📁 โครงสร้างโฟลเดอร์ (Repository Structure)

| โฟลเดอร์ | เนื้อหา | สำหรับนักศึกษา |
| :--- | :--- | :--- |
| **`handouts/`** | เอกสารประกอบการสอน บทที่ 2 (`Ch02-Metrology...docx`) | อ่านทบทวน |
| **`slides/`** | สไลด์บรรยายประกอบการสอน (`Week02-Slides...pptx`) | อ่านประกอบคาบ |
| **`guides/`** | คู่มือติดตั้ง **ESP-IDF `v5.4`** (`eim`) และ Bring-up ESP32-C6 (Windows / macOS) | ทำตามก่อนเริ่ม Lab 01 |
| **`labsheet/`** | **ใบงานปฏิบัติการที่ 1 (`Lab01-...md`) และใบงานย่อย (`Lab01B-...md`)** | **แก้ไขเติมคำตอบลงในไฟล์นี้โดยตรง** |
| **`firmware/`** | โปรเจกต์เริ่มต้น `lab01_hello_banner` และ `lab01b_rgb_led` (ESP-IDF + `lab_banner.h`) | แก้ `STUDENT_ID` / `STUDENT_NAME` แล้ว Build & Flash |
| **`assets/`** | การ์ดกิจกรรมเกมดีดปากกา (Pen-Flick Metrology Cards A4 PDF) | เอกสารกิจกรรมในห้อง |
| **`images/`** | โฟลเดอร์เก็บภาพหลักฐานของนักศึกษา (เช่น `67030000-lab01-banner.png`) | แนบภาพแคปหน้าจอ Serial Monitor |

---

## 📤 ขั้นตอนการทำและส่งงาน (สำหรับ `git diff` Grading)

1. **Fork / Clone** Repository นี้ (ห้ามวางในโฟลเดอร์ที่มีช่องว่างหรือภาษาไทย สำหรับโปรเจกต์ ESP-IDF)
2. เปิดไฟล์ใบงานใน **`labsheet/`** แล้ว **เติมคำตอบ ตัวเลขที่วัดได้ และผลการคำนวณลงในไฟล์ Markdown นั้นโดยตรง**
3. นำภาพแคปหน้าจอ Serial Monitor (ที่มี **ใบปะหน้า 4 รายการ**: สัปดาห์/ชื่อแล็บ, ชื่อ–รหัส นศ., เวลา Build, `Board ID` MAC) มาวางใน **`images/`**
4. **ห้ามคอมมิตโฟลเดอร์ `build/`** (`.gitignore` ตั้งค่ากันไว้ให้แล้ว)
5. Commit และเปิด **Pull Request** กลับมาที่องค์กรรายวิชา (อาจารย์จะตรวจคำตอบจาก `git diff labsheet/`)
