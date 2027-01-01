#pragma once

#include "../stdlib/stdlib.hpp"
#include "../drivery/obrazovka.hpp"
#include "../drivery/klavesnice.hpp"
#include "../cpu/timer.hpp"
#include "../cpu/isr.hpp"
#include "../stdlib/string.hpp"
#include "../kernel/zpracovani_vstupu.hpp"
#include "../kernel/uzivatelsky_prikaz.hpp"

#include "../drivery/disk/disk.hpp"

void uzivatelsky_prikaz(char prikaz[] = {});
