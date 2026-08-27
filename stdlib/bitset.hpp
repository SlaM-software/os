#pragma once

#include "../stdlib/int.hpp"
#include "../stdlib/math.hpp"

#define WORD uint8_t
#define BITU_NA_WORD (sizeof(WORD) *8)

namespace std {
	template<uint16_t pocet_bitu> class bitset {
		WORD data[(pocet_bitu +BITU_NA_WORD -1) /BITU_NA_WORD];

	public:

		bitset(bool bool_hodnota = 0) {
			WORD hodnota = bool_hodnota ? WORD(~0) : WORD(0);
//			if (bool_hodnota) { hodnota = WORD(~0);}
			for (uint16_t i = 0; i < ((pocet_bitu +BITU_NA_WORD -1) /BITU_NA_WORD); i++) {
				data[i] = hodnota;
			}
		}

		bool operator[](uint16_t index) { return (data[index >> 3] >> (index %BITU_NA_WORD)) & 1;}

		bool at(uint16_t index) { return (data[index >> 3] >> (index %BITU_NA_WORD)) & 1;}
		void set(uint16_t index) { data[index >> 3] |= 1u << (index %(BITU_NA_WORD));}
		void reset(uint16_t index) { data[index >> 3] &= ~(1u << (index %(BITU_NA_WORD)));}
		void flip(uint16_t index) { data[index >> 3] ^= 1u << (index %(BITU_NA_WORD));}

		uint16_t prvni(bool hodnota) {
			uint16_t index = 0;
			while (at(index) != hodnota && index < pocet_bitu) { index++;}
			return index;
		}

/*		uint16_t prvni(bool hodnota, uint8_t opakovani_hodnoty = 1) {
			uint16_t index = 0;
			do {
				while (at(index) != hodnota && index < pocet_bitu) {
					if (index == pocet_bitu) { return index;}
					index++;
				}

				uint8_t i = 0;
				while (at(index +i) == hodnota && i < opakovani_hodnoty) {
					if (i >= opakovani_hodnoty) { return index;}
					i++;
				}
			} while (index < pocet_bitu);

			return index;
		}*/
	};
}
