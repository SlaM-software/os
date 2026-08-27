#include "../drivery/rozlozeni_klaves.hpp"

const char *sc_jmeno[POCET_KLAVES] = { "ERROR",
		"Esc",
		    "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "+", "-", "BackSpace",
	   "Tab", "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "(", ")", "Enter",
     "L Ctrl", "A", "S", "D", "F", "G", "H", "J", "K", "L", ";", "\"", ";", // ; je ta klavesa pod ESC
"L Shift", "\\", "Z", "X", "C", "V", "B", "N", "M", ",", ".", "/", "R Shift",
		// "\\" je ta klavesa nad R Shiftem

	"KP *", "L Alt", "SpaceBar"
};

const char sc_ascii[POCET_KLAVES] = { '\0',
	0x1B, // 1b == ESC
	   '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '+', '-', '\0', // \b == 8 == BackSpace
   '\0', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '(', ')', '\0', // \n == Enter
	 '\0', 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '"', ';', // ; je ta klavesa pod ESC
 '\0', '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', '\0',
	// '\\' je ta klavesa nad R Shiftem

	'*', '\0', ' '
};

const char sc_ascii2[POCET_KLAVES] = { '\0',
    0x1B, // 1b == ESC
       '+', '2', '3', '4', '5', '6', '7', '8', '9', '0', '_', '-', '\0', // \b == 8 == BackSpace
   '\0', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\0', // \n == Enter
     '\0', 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '!', '~', // ; je ta klavesa pod ESC
 '\0', '\\', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', ',', ':', '?', '\0',
    // '\\' je ta klavesa nad R Shiftem

    '*', '\0', ' '
};

