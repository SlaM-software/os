#include "../libc/iostream.h"

char *std::cin(char& str[]) {
	input_mody |= 2;

	while (input_mody & 2) {}

	str = input_buffer;
	return str;
}
