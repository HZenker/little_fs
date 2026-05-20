#ifndef DATA_STRUCT_HPP_
#define DATA_STRUCT_HPP_

// project data structures
extern "C" {
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "esp_vfs.h"
#include "esp_vfs_fat.h"
#include "sdkconfig.h"

}
#pragma pack(push, 1)           // Deaktiviere Padding (setze Alignment auf 1 Byte)
typedef struct elementsInfo {
    uint16_t count;
    int64_t time_internal;
    char flag[16];
} elements_exist;
#pragma pack(pop) 

#endif // DATA_STRUCT_HPP

