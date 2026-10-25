#pragma once

#include "../cpu/porty.hpp"
#include "../drivery/obrazovka.hpp"
#include "../stdlib/string.hpp"

#define DISK_BLOCK_SIZE 512

const uint8_t BIOS_MAGICNUM[2] = {0x55, 0xaa};
const uint8_t SLAMFS_MAGICNUM[9] = {0xeb, 0xfe, 'S', 'l', 'a', 'M', 0xF5, 0x55, 0xaa};

struct disk_superblock_t {
	uint8_t bootsector[DISK_BLOCK_SIZE -sizeof(SLAMFS_MAGICNUM) -5] = {};
	uint16_t pocet_bloku = 0;
	uint16_t pocet_inode_bloku = 0;
	uint8_t pocet_inode_na_blok = 16;
	uint8_t magicnum[sizeof(SLAMFS_MAGICNUM)] = {};
};

void disk_zapsat_sektor(uint32_t LBA, uint8_t data[]);
uint8_t* disk_precist_sektor(uint32_t LBA, uint8_t data[]);

uint8_t disk_format_zjistit();
