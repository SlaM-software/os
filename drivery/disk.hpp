#pragma once

#include "../cpu/porty.hpp"
#include "../drivery/obrazovka.hpp"
#include "../stdlib/string.hpp"

#define DISK_BLOCK_SIZE 512

void disk_zapsat_sektor(uint32_t LBA, uint8_t data[]);
uint8_t* disk_precist_sektor(uint32_t LBA, uint8_t data[]);

void zjistit_disk_format();
