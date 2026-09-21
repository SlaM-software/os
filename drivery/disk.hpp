#pragma once

#include "../cpu/porty.hpp"
#include "../drivery/obrazovka.hpp"
#include "../stdlib/string.hpp"

void disk_zapsat_sektor(uint32_t LBA, uint8_t data[]);
void disk_precist_sektor(uint32_t LBA, uint8_t data[]);
