/*
 * SPDX-FileCopyrightText: 2021-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Unlicense OR CC0-1.0
 */
extern "C" {
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "esp_vfs.h"
#include "esp_vfs_fat.h"
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "driver/pulse_cnt.h"
#include "driver/gpio.h"
#include "esp_sleep.h"
#include "esp_timer.h"
#include "esp_partition.h"
#include "esp_chip_info.h"
//#include "esp_sntp.h"
#include "esp_flash.h"
}
#include <sys/time.h>
#include <iostream>
#include <fstream>
#include <thread>
#include <algorithm>
#include <chrono>
#include <memory>
#include <string>
#include <sstream>
#include <vector>

#include "data_struct.hpp"
#include "ancor.hpp"

using namespace std;

static char *TAG = "little_fs";

#define CONFIG_LITTLEFS_CACHE_SIZE 512
#define CONFIG_LITTLEFS_ATTR_COUNT 4
#define CONFIG_LITTLEFS_MAX_PARTITIONS 3

// Mount path for the partition
const char *base_path = "/spiflash";

// Handle of the wear levelling library instance
wl_handle_t s_wl_handle = WL_INVALID_HANDLE;

// Type definitions
typedef uint32_t lfs_size_t;
typedef uint32_t lfs_off_t;

typedef int32_t  lfs_ssize_t;
typedef int32_t  lfs_soff_t;



uint16_t g_count(0);  //how many times run the program.
auto st1 = [](char* sc,std::string& sflag) {
        size_t slen = sflag.length();
        char sout[16] = {0};
        for(size_t i = 0; i < 16; i++) {
            if((i == (size_t)(slen)) || (sflag.data()[i] == 0x00)) {
                sout[i] = '\n';
                break;
            }
            sout[i] = (char)(sflag[i]);
            sout[i] = (char)(sflag.data()[i]);
            cout << "sflag char: " << sflag.data()[i] << "  -  " << sout[i] << endl;
        }
        memcpy(sc,sout, slen);
        return sout;
    };


extern "C" void app_main(void)
{
    cout << "program little_fs: Mounting FAT filesystem" << endl;

    std::shared_ptr <ancor> Ancor(new ancor());
    // use class as shared pointer.
    auto ancor = Ancor.get();           //method 1: use get() to get raw pointer from shared pointer.
    auto an    = ancor->getInstance();     //method 2: use getInstance() to get singleton instance of class, this is the same as method 1 in this case.
    // first mount FATFS, this is necessary after restart.
    esp_err_t e_err = ancor->fat_mount(s_wl_handle);
    if (e_err != ESP_OK) {
        //ESP_LOGE(TAG, "Failed to mount FATFS (%s)", esp_err_to_name(err));
        cout << "Failed to mount FATFS (" << esp_err_to_name(e_err) << ")" << endl;
        return;
    }
    cout << "Filesystem mounted" << endl;
    string filename = "existenz.txt";
    std::string sline {};
    std::string stest = ancor->getString();
    cout << "String from ancor class: " << stest << endl;
    stest = ancor->verfyfilecontent(filename,sline);
    cout << "File content: " << sline << "- " << stest << endl;

    // demo build new content in case of old content.
    if(sline.find("Hello") == 0) {
        cout << "File content is same as new content, not writing to file" << endl;
        sline = "the black brown fox jumps over the lazy dog\n";
        g_count = 0;
    } else if (sline.find("black") != string::npos)  {
        cout << "File content is different from new content, writing to file" << endl;
        sline = "the esp32 world is new and exciting\n";
    } else if (sline.find("esp32") != string::npos)  {
        cout << "File content is different from new content, writing to file" << endl;
        sline = "Hello embedded world\n";
    } else {
        cout << "File content is empty by the first time, writing to file" << endl;
        sline = "Hello World!\n";
    }
    cout << "New file content to write: " << filename << "  " << sline << endl;
    if(an->writefilecontent(filename, sline)) {
        cout << "File written successfully" << endl;
        g_count += 1;
    } else {
        cout << "Failed to write file" << endl;
    }
    
    // get number of elements from struct elementsInfo, saved in PSRAM
    string fileStru = "elements.reg";
    size_t nElements = an->read_numberElemts(fileStru);
    g_count = ++nElements;
    
    // Open file for reading verifying content, use std::vector.
    ESP_LOGI(TAG, "Reading file");
    std::vector<std::string> a = an->readfile_linebyline(filename);
    for(const auto& line : a) {
        cout << "File content read by line: " << line << endl;
    }

    //using file with structure, this is just for demo.
    string sflag {"counter"};
    elementsInfo elementtowrite{ g_count, 12 };
    strcpy(elementtowrite.flag, sflag.c_str());
    elementtowrite.time_internal = esp_timer_get_time();        // mycro sec

    vector<elementsInfo> vElements;
    vElements.emplace_back(elementtowrite);
    
    bool bsave = ancor->append_struElemt(fileStru, elementtowrite);

    elementsInfo lastElem = ancor->read_struElemts(fileStru, vElements);
    cout << "size vElements: " << vElements.size() << endl;

    // Unmount FATFS
    ESP_LOGI(TAG, "Unmounting FAT filesystem");

    ESP_ERROR_CHECK(esp_vfs_fat_spiflash_unmount_rw_wl(base_path, s_wl_handle));

    ESP_LOGI(TAG, "Done");
}
