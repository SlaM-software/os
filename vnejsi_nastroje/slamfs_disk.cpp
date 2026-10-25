#include <fstream>
#include <iostream>
#include <cstdint>
#include <iomanip>
#include <vector>

const uint8_t MAGICNUM[9] = {0xeb, 0xfe, 'S', 'l', 'a', 'M', 0xF5, 0x55, 0xaa};

#define BLOCK_SIZE 512
#define BOOTSECT_SIZE BLOCK_SIZE -sizeof(MAGICNUM)

const std::string CKS_IMAGE = "/home/martin/os/bin/disk.bin";

uint8_t bootsect[512] = {};

int s_open_err(const std::string cks) {
	std::cerr << "Chyba pri otevirani souboru " << cks << "\n";
	return 1;
}

void overwrite_error(uint8_t i) {
	std::cout << "V bootsectoru by doslo k prepsani dat na pozici " << BOOTSECT_SIZE + i << "!\nUkoncovani programu!\n";
	exit(1);
}

int main() {
	std::fstream image_f(CKS_IMAGE, std::ios::binary | std::ios::in | std::ios::out);
	if (!image_f.is_open()) { return s_open_err(CKS_IMAGE);}

	image_f.seekp((BLOCK_SIZE*2) -sizeof(MAGICNUM));
	image_f.write(reinterpret_cast<const char *>(MAGICNUM), sizeof(MAGICNUM));

	image_f.close();

	return 0;
}
