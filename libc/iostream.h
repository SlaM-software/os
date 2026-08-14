#pragma once

#include "../drivery/obrazovka.h"
#include "../libc/string.h"

#define std::endl '\n'

namespace std {
	class cout {
		void operator<<(const char str[]) { kprint(str);}
		void operator<<(const char ch) { kprint(ch);}

		void operator<<(const int cislo) { kprint(i2a(cislo));}
	}

	class cin {
		char *operator>>(char& str[]);
	}
}
