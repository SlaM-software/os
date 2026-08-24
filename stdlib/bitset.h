#pragma once

#include "../stdlib/int.h"
#include "../stdlib/math.h"

#define WORD uint8_t
// #define WORD_SIZE sizeof(WORD);

namespace std {
	template<uint16_t velikost> class bitset {
		WORD data[(velikost +(sizeof(WORD) -1)) /sizeof(WORD)];

	public:

		bitset(bool bool_hodnota) {
			WORD hodnota = 0x00;
			if (bool_hodnota) { hodnota = WORD(1);}
			for (uint16_t i = 0; i < (velikost +7 /sizeof(WORD)); i++) {
				data[i] = hodnota;
			}
		}

		bool operator[](uint16_t index) { return (data[index >> 3] >> (index %sizeof(WORD))) & 1;}

		void set(uint16_t index) { data[index >> 3] |= 1u << (index %(sizeof(WORD) *8));}
		void reset(uint16_t index) { data[index >> 3] &= ~(1u << (index %(sizeof(WORD) *8)));}
		void flip(uint16_t index) { data[index >> 3] ^= 1u << (index %(sizeof(WORD) *8));}

/*		uint16_t prvni(bool hodnota) {
			uint16_t bajt_index = 0, bit_index = 0;
			while (data[bajt_index] != WORD(hodnota) && (bajt_index < velikost /sizeof(WORD))) { bajt_index++;}
			while ((((data[bajt_index] >> ((sizeof(WORD) *8) -1u -bit_index)) & 1u) != hodnota) && (bit_index < (sizeof(WORD) *8))) {
				kprint(i2a(bit_index));
				kprint(", ");
				kprint(i2a((data[bajt_index] >> (sizeof(WORD) *8) -1u -bit_index) & 1u));
				kprint('\n');
				bit_index++;
			}

			return (bajt_index | bit_index);
		} */
	};
}
