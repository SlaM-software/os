#pragma once

#include "../stdlib/int.hpp"

#define nizsich_16(adresa) (uint16_t)((adresa) & 0xFFFF);
#define vyssich_16(adresa) (uint16_t)(((adresa) >> 16) & 0xFFFF);
