#pragma once

#include "../stdlib/int.h"
#include "../stdlib/math.h"

namespace std {
/*	class byte {
	public:

		uint8_t data = 0;

		void set(uint8_t index) { data |= 1 << (index %8);}
		void reset(uint8_t index) { data &= 1 << (index %8);}
	}; */

	template<uint16_t velikost> class bitset {
		uint8_t data[(velikost +7) /8];

	public:

		bitset(bool bool_hodnota) {
			uint8_t hodnota = 0;
			if (bool_hodnota) { hodnota = 0xFF;}
			for (uint16_t i = 0; i < velikost; i++) {
				data[i] = hodnota;
			}
		}

		bool operator[] (uint16_t index) { return (data[index >> 3] >> index %8) & 1;}
//		byte* operator[] (uint16_t index) { return &data[index >> 3];}
		void set(uint16_t index) { data[index >> 3] |= 1 << (index %8);}
		void reset(uint16_t index) { data[index >> 3] &= 1 << (index %8);}
		void flip(uint16_t index) { data[index >> 3] ^= 1 << (index %8);}
	};
}
