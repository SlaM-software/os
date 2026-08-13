#include "../libc/math.h"

namespace std {
	int ceil(float float_cislo) {
		if (float_cislo % 1 == 1) {
			return (int)(float_cislo);
		}

		int cislo = (int)(float_cislo) +1;

		return cislo;
	}
}
