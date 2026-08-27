#pragma once

#include "../drivery/obrazovka.hpp"
#include "../stdlib/string.hpp"
#include "../kernel/zpracovani_vstupu.hpp"

namespace std {
	const char endl = '\n';

	class cout {
		void operator<<(const char str[]) { kprint(str);}
		void operator<<(const char ch) { kprint(ch);}

		void operator<<(const int cislo) { kprint(i2a(cislo));}
	};

	class cin {
		private:
			char* input_str = nullptr;
		public:
			char* operator>>(char input_str[]) {
				input_mody |= 2;

				while (input_mody & 2) {}

				str_set(input_buffer, input_str);

				input_mody &= ~2;

				return input_str;
			}
	};
}
