#pragma once
#include <stdio.h>
#include "esp_mac.h"

// ===== แก้ไขข้อมูลนักศึกษาตรงนี้ก่อน Build & Flash =====
#define LAB_WEEK       "Week 02"
#define LAB_TITLE      "Lab 01 - ESP32-C6 Bring-up & Voltage Divider"
#define STUDENT_ID     "67030000"
#define STUDENT_NAME   "Somchai Jaidee"   // ใช้ภาษาอังกฤษ ป้องกันฟอนต์เพี้ยนบน Monitor
// ======================================================

static inline void print_lab_banner(void)
{
    uint8_t mac[6];
    esp_efuse_mac_get_default(mac);

    printf("\n");
    printf("============================================================\n");
    printf("  03376130 Sensors & Transducers | %s\n", LAB_WEEK);
    printf("  Lab     : %s\n", LAB_TITLE);
    printf("  Student : %s (%s)\n", STUDENT_ID, STUDENT_NAME);
    printf("  Built   : %s %s\n", __DATE__, __TIME__);
    printf("  Board ID: %02X:%02X:%02X:%02X:%02X:%02X\n",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    printf("============================================================\n\n");
}
