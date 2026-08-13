#include "../drivery/rozlozeni_klaves.h"

const char *sc_jmeno[POCET_KLAVES] = { "ERROR",
		"Esc",
		    "1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "+", "-", "BackSpace",
	   "Tab", "Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "(", ")", "Enter",
     "L Ctrl", "A", "S", "D", "F", "G", "H", "J", "K", "L", ";", "\"", ";", // ; je ta klavesa pod ESC
"L Shift", "\\", "Z", "X", "C", "V", "B", "N", "M", ",", ".", "/", "R Shift",
		// "\\" je ta klavesa nad R Shiftem

	"KP *", "L Alt", "SpaceBar"
};

const char sc_ascii[POCET_KLAVES] = { '?',
	0x1B, // 1b == ESC
	   '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '+', '-', '\b', // \b == 8 == BackSpace
   '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '(', ')', '\n', // \n == Enter
	 '?', 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '"', ';', // ; je ta klavesa pod ESC
 '?', '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', '?',
	// '\\' je ta klavesa nad R Shiftem

	'*', '?', ' '
};

const char sc_ascii2[POCET_KLAVES] = { '?',
    0x1B, // 1b == ESC
       '+', '2', '3', '4', '5', '6', '7', '8', '9', '0', '_', '-', '\b', // \b == 8 == BackSpace
   '\t', 'Q', 'W', 'E', 'R', 'T', 'Y', 'U', 'I', 'O', 'P', '{', '}', '\n', // \n == Enter
     '?', 'A', 'S', 'D', 'F', 'G', 'H', 'J', 'K', 'L', ':', '!', '~', // ; je ta klavesa pod ESC
 '?', '\\', 'Z', 'X', 'C', 'V', 'B', 'N', 'M', ',', ':', '?', '?',
    // '\\' je ta klavesa nad R Shiftem

    '*', '?', ' '
};

