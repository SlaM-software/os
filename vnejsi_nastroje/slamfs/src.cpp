#include <fstream>
#include <iostream>
#include <cstdint>
#include <iomanip>
#include <vector>

const uint8_t MAGICNUM[6] = {'S', 'l', 'a', 'M', 'F', 'S'};

#define BLOCK_SIZE 512
#define BOOTSECT_SIZE BLOCK_SIZE -sizeof(MAGICNUM)

/*struct superblock_s {
	const uint8_t MAGICNUM[8] = MAGICNUM;
};*/

const std::string CKS_BOOTSECT = "../bin/bootsect.bin";
const std::string CKS_DISK = "../bin/disk.bin";
const std::string CKS_KERNEL = "../bin/kernel.bin";
// const std::string CKS_OS_IMAGE = "../bin/os-image.bin";
const std::string CKS_IMAGE = "image.bin";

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
	std::fstream bootsect_f(CKS_BOOTSECT, std::ios::binary | std::ios::in | std::ios::app);
	if (!bootsect_f.is_open()) { return s_open_err(CKS_BOOTSECT);}
	std::fstream disk_f(CKS_DISK, std::ios::binary | std::ios::out | std::ios::trunc);
	if (!disk_f.is_open()) { return s_open_err(CKS_DISK);}
	std::fstream kernel_f(CKS_KERNEL, std::ios::binary | std::ios::in | std::ios::app);


	std::fstream image_f(CKS_IMAGE, std::ios::binary | std::ios::in | std::ios::out);
	if (!image_f.is_open()) { return s_open_err(CKS_IMAGE);}

/*	{
		uint8_t misto_pro_magicnum[sizeof(MAGICNUM)] = {};
		image_f.seekg(BOOTSECT_SIZE);
		image_f.read(reinterpret_cast<char *>(misto_pro_magicnum), sizeof(MAGICNUM));
		uint8_t i = 0;

//		for (uint8_t bajt : misto_pro_magicnum) { std::cout << int(bajt) << "\n";}

		for (; i < (sizeof(MAGICNUM) -2); i++){
			if (misto_pro_magicnum[i] != 0x00) { overwrite_error(i);}
		}
		if (misto_pro_magicnum[i] != 0x55) { overwrite_error(i);}
		i++;
		if (misto_pro_magicnum[i] != 0xaa) { overwrite_error(i);}
	} */

	image_f.seekp((BLOCK_SIZE*2) -sizeof(MAGICNUM));
	image_f.write(reinterpret_cast<const char *>(MAGICNUM), sizeof(MAGICNUM));

	image_f.close();

	return 0;
}
