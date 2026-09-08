#include <fstream>
#include <iostream>
#include <cstdint>
#include <iomanip>
#include <vector>

const uint8_t MAGICNUM[8] = {'S', 'l', 'a', 'M', 'F', 'S', 0x55, 0xAA};

#define BOOTSECT_SIZE 512 -sizeof(MAGICNUM)

const std::string CKS_BOOTSECT = "../bin/bootsect.bin";
const std::string CKS_DISK = "../bin/disk.bin";
const std::string CKS_KERNEL = "../bin/kernel.bin";
// const std::string CKS_OS_IMAGE = "../bin/os-image.bin";
const std::string CKS_IMAGE = "image.bin";

/*uint8_t bootsect[512] = {};
std::vector<uint8_t> kernel = {};
*/
int s_open_err(const std::string cks) {
	std::cerr << "Chyba pri otevirani souboru " << cks << "\n";
	return 1;
}

int main() {
/*	std::fstream bootsect_s(CKS_BOOTSECT, std::ios::binary | std::ios::in | std::ios::app);
	if (!bootsect_s.is_open()) { return s_open_err(CKS_BOOTSECT);}
	std::fstream disk_s(CKS_DISK, std::ios::binary | std::ios::out | std::ios::trunc);
	if (!disk_s.is_open()) { return s_open_err(CKS_DISK);}
	std::fstream kernel_s(CKS_KERNEL, std::ios::binary | std::ios::in | std::ios::app);

//	bootsect_s.seekg(0);
	bootsect_s.read(reinterpret_cast<char*>(bootsect), sizeof(bootsect) -sizeof(MAGICNUM));
	bootsect_s.close();

	{
		uint8_t k = 0;
		for (uint16_t i = sizeof(bootsect) -sizeof(MAGICNUM); k < sizeof(MAGICNUM); i++, k++) {
			bootsect[i] = MAGICNUM[k];
		}
	}

/*	for (uint16_t i = 0; i < sizeof(bootsect); i++) {
		std::cout << std::hex << std::setw(2) << std::setfill('0') << int(bootsect[i]) << " ";
		if ((i +1) % 16 == 0) { std::cout << "\n";}
	}
	std::cout << "\n"; //

	disk_s.seekp(0);
	disk_s.write(reinterpret_cast<char*>(bootsect), sizeof(bootsect));

	kernel_s.seekg(0);
	kernel_s.read(reinterpret_cast<char *>(kernel), std::ios::end -std::ios::beg);
	kernel_s.close();

	disk_s.write(reinterpret_cast<char *>(kernel), sizeof(kernel)); */

	std::fstream image_s(CKS_IMAGE, std::ios::binary | std::ios::in | std::ios::out);
	if (!image_s.is_open()) { return s_open_err(CKS_IMAGE);}
/*	std::fstream disk_s(CKS_DISK, std::ios::binary | std::ios::trunc);
	if (!disk_s.is_open()) { return s_open_err(CKS_DISK);}
*/

	image_s.seekp(BOOTSECT_SIZE);

	image_s.write(reinterpret_cast<const char *>(MAGICNUM), sizeof(MAGICNUM));

	image_s.close();

	return 0;
}
