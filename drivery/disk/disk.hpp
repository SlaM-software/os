#pragma once

#include "../../stdlib/int.hpp"
#include "../../cpu/porty.hpp"
#include "../../drivery/obrazovka.hpp"
#include "../../stdlib/string.hpp"
#include "../../cpu/timer.hpp"

#define DISK_BLOCK_SIZE 512


const uint8_t BIOS_MAGICNUM[2] = {0x55, 0xaa};
const uint8_t SLAMFS_MAGICNUM[8] = {'S', 0x1a, 'M', 0xF5};

// inicializace
void LBA48_init();

// zapis
uint8_t disk_zapsat_sektor(uint64_t LBA, const uint8_t data[]);

uint8_t disk_zapsat_sektor_LBA28(uint32_t LBA, const uint8_t data[]);
uint8_t disk_zapsat_sektor_LBA48(uint8_t lba48[6], const uint8_t data[]);
// cteni
uint8_t* disk_precist_sektor(uint64_t LBA, uint8_t data[]);

uint8_t* disk_precist_sektor_LBA28(uint32_t LBA, uint8_t data[]);
uint8_t* disk_precist_sektor_LBA48(uint8_t lba48[6], uint8_t data[]);

// formaty
uint8_t disk_format_zjistit();
