#include "../drivery/disk.hpp"

// LBA = Logical Block Addressing
// CHS = Cylinder Head Sector
// BSY = Busy
// DRQ = Data ReQuest

void disk_zapsat_sektor(const uint32_t LBA, uint8_t data[]) {
	while ((port_byte_in(0x1F7) & 0b10000000)) {} // nejvyssi bit je 1 pokud je disk BSY

	port_byte_out(0x1F6, 0b11100000 | ((LBA >> 24) &0x0F)); /* 11100000 (zprava doleva):
		0-3. bit: prepise se nejvyssimi bity LBA
		4: 0=Master (primarni disk), 1=Slave(sekundarni disk)
		5: vzdy 1
		6: 1=LBA mod, 0=CHS mod
		7: vzdy 1
	*/

	port_byte_out(0x1F3, ((LBA)			& 0xFF));
	port_byte_out(0x1F4, ((LBA >> 8)	& 0xFF));
	port_byte_out(0x1F5, ((LBA >> 16)	& 0xFF));

	port_byte_out(0x1F2, 1); // 1 je jeden sektor, 0 je 256 sektoru

	port_byte_out(0x1F7, 0x30); // 0x30 = write prikaz

	while (!(port_byte_in(0x1F7) & 0x08)) {} // na 3. bitu zprava je DRQ

	uint16_t* ukazatel_na_data = (uint16_t*)data;
	for (uint16_t i = 0; i < (DISK_BLOCK_SIZE >> 1); i++) {
		port_word_out(0x1F0, ukazatel_na_data[i]);
	}

	while ((port_byte_in(0x1F7) & 0b10000000)) {}

	if ((port_byte_in(0x1F7) & 0b00000001)) {
		kprint("chyba pri zapisu: ");
		uint8_t chyba = port_byte_in(0x1F1);
		kprint(bin2a(chyba));
	}
}

uint8_t* disk_precist_sektor(const uint32_t LBA, uint8_t data[]) {
	while ((port_byte_in(0x1F7) & 0b10000000)) {} // nejvyssi bit je 1 pokud je disk BSY

	port_byte_out(0x1F6, 0b11100000 | ((LBA >> 24) &0x0F)); /* 11100000 (zprava doleva):
		0-3. bit: prepise se nejvyssimi bity LBA
		4: 0=Master (primarni disk), 1=Slave(sekundarni disk)
		5: vzdy 1
		6: 1=LBA mod, 0=CHS mod
		7: vzdy 1
	*/

	port_byte_out(0x1F3, ((LBA)			& 0xFF));
	port_byte_out(0x1F4, ((LBA >> 8)	& 0xFF));
	port_byte_out(0x1F5, ((LBA >> 16)	& 0xFF));

	port_byte_out(0x1F2, 1); // 1 je jeden sektor, 0 je 256 sektoru

	port_byte_out(0x1F7, 0x20); // 0x20 = read prikaz

	while (!(port_byte_in(0x1F7) & 0x08)) {} // na 3. bitu zprava je DRQ

	uint16_t* ukazatel_na_data = (uint16_t*)data;
	for (uint16_t i = 0; i < (DISK_BLOCK_SIZE >> 1); i++) {
		ukazatel_na_data[i] = port_word_in(0x1F0);
	}

	while ((port_byte_in(0x1F7) & 0b10000000)) {}

	if ((port_byte_in(0x1F7) & 0b00000001)) {
		kprint("chyba pri cteni: ");
		uint8_t chyba = port_byte_in(0x1F1);
		kprint(bin2a(chyba));
	}

	return (uint8_t*)ukazatel_na_data;
}


/* uint8_t disk_format_zjistit() {
	disk_superblock_t superblock;
	disk_precist_sektor(0, reinterpret_cast<uint8_t*>(&superblock));
*/
/*	for (uint16_t i = 0; i < sizeof(superblock); i++) {
		kprint(hex2a(superblock[i]));
		kprint(' ');
	}
	kprint('\n'); */

/*	{
		uint8_t i = 0;
		while ((i < sizeof(SLAMFS_MAGICNUM)) && superblock.magicnum[i] == SLAMFS_MAGICNUM[i]) {
			i++;
		}
		if (i == sizeof(SLAMFS_MAGICNUM)) {
			return 1;
		}
	}

	return 0;
} */
