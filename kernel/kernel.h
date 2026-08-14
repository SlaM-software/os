#pragma once

#include "../libc/stdlib.h"
#include "../drivery/obrazovka.h"
#include "../drivery/klavesnice.h"
#include "../cpu/timer.h"
#include "../cpu/isr.h"
#include "../libc/string.h"
#include "../libc/zpracovani_vstupu.h"

void uzivatelsky_prikaz(char prikaz[] = {});
