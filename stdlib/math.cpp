#include "../stdlib/math.hpp"

namespace std {
	int ceil(float float_cislo) {
		return static_cast<int>(float_cislo +0.5);
/*		int cislo = static_cast<int>(float_cislo);
		if (float_cislo == cislo) {
			return cislo;
		}
		cislo++;
		float_cislo = cislo;

		return cislo; */
	}
}
