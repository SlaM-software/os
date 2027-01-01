#include "../../drivery/disk/disk.hpp"

// LBA = Logical Block Addressing
// CHS = Cylinder Head Sector
// BSY = Busy
// DRQ = Data ReQuest

/* zjistovani formatu:
 *		1 = SlaMFS
 */

void LBA48_init() {
	// <soft_reset>
	port_byte_out(0x1F6, 0x40);
	port_byte_out(0x3F6, 0x04);
	for (uint16_t i = 0; i < 10000; i++) { asm volatile("nop");}
	port_byte_out(0x3F6, 0x00);
	// </soft_reset>
}

uint8_t disk_zapsat_sektor(const uint64_t LBA, const uint8_t data[]) {
	if ((LBA >> 28) == 0) {
		return disk_zapsat_sektor_LBA28(LBA, data);
	}

	uint8_t lba48[6];
	for (uint8_t i = 0; i < 6; i++) {
		lba48[i] = (LBA >> (i *8)) & 0xFF;
	}
	return disk_zapsat_sektor_LBA48(lba48, data);
}

uint8_t* disk_precist_sektor(const uint64_t LBA, uint8_t data[]) {
	if ((LBA >> 28) == 0) {
		return disk_precist_sektor_LBA28(LBA, data);
	}

	uint8_t lba48[6];
	for (uint8_t i = 0; i < 6; i++) {
		lba48[i] = (LBA >> (i *8)) & 0xFF;
	}
	return disk_precist_sektor_LBA48(lba48, data);
}

uint8_t disk_zapsat_sektor_LBA28(const uint32_t LBA, const uint8_t data[]) {
	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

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

	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

	if ((port_byte_in(0x1F7) & 0x01)) {
		kprint("chyba pri zapisu LBA28: ");
		uint8_t chyba = port_byte_in(0x1F1);
		kprint(bin2a(chyba));
		kprint('\n');
		return 1;
	}

	return 0;
}

uint8_t* disk_precist_sektor_LBA28(const uint32_t LBA, uint8_t data[]) {
	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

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

	{
		bool disk_byl_zaneprazdnen = 0;
			if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

	if ((port_byte_in(0x1F7) & 0x01)) {
		kprint("chyba pri cteni LBA28: ");
		uint8_t chyba = port_byte_in(0x1F1);
		kprint(bin2a(chyba));
		kprint('\n');
	}

	return (uint8_t*)ukazatel_na_data;
}

uint8_t disk_zapsat_sektor_LBA48(uint8_t lba48[6], const uint8_t data[]) {
	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

	port_byte_out(0x1F6, 0x40);
	// 0x40 = Master, 0x50 = Slave

	port_byte_out(0x1F2, 0);
	port_byte_out(0x1F3, lba48[3]);
	port_byte_out(0x1F4, lba48[4]);
	port_byte_out(0x1F5, lba48[5]);

	port_byte_out(0x1F2, 1); // 1 je jeden sektor, 0 je 256 sektoru
	port_byte_out(0x1F3, lba48[0]);
	port_byte_out(0x1F4, lba48[1]);
	port_byte_out(0x1F5, lba48[2]);

	port_byte_out(0x1F7, 0x34); // 0x34 = extended write prikaz

	{
		bool disk_byl_zaneprazdnen = 0;
			if ((port_byte_in(0x1F7) & 0x08)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK DRQ", 1, 70);
		}
		while (!(port_byte_in(0x1F7) & 0x08)) {} // 3. bit je 1 pokud je disk DRQ
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

//	while (!(port_byte_in(0x1F7) & 0x08)) {} // na 3. bitu zprava je DRQ

	uint16_t* ukazatel_na_data = (uint16_t*)data;
	for (uint16_t i = 0; i < (DISK_BLOCK_SIZE >> 1); i++) {
		port_word_out(0x1F0, ukazatel_na_data[i]);
	}

	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

	if ((port_byte_in(0x1F7) & 0x01)) {
		kprint("chyba pri zapisu LBA48: ");
		uint8_t chyba = port_byte_in(0x1F1);
		kprint(bin2a(chyba));
		kprint('\n');
		return 1;
	}

	return 0;
}

uint8_t* disk_precist_sektor_LBA48(uint8_t lba48[6], uint8_t data[]) {
	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

	port_byte_out(0x1F6, 0x40);
    // 0x40 = Master, 0x50 = Slave

    port_byte_out(0x1F2, 0);
    port_byte_out(0x1F3, lba48[3]);
    port_byte_out(0x1F4, lba48[4]);
    port_byte_out(0x1F5, lba48[5]);

    port_byte_out(0x1F2, 1); // 1 je jeden sektor, 0 je 256 sektoru
    port_byte_out(0x1F3, lba48[0]);
    port_byte_out(0x1F4, lba48[1]);
    port_byte_out(0x1F5, lba48[2]);

	port_byte_out(0x1F7, 0x24); // 0x24 = extended read prikaz

	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x08)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK DRQ", 1, 70);
		}
		while (!(port_byte_in(0x1F7) & 0x08)) {} // 3. bit je 1 pokud je disk DRQ
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

	uint16_t* ukazatel_na_data = (uint16_t*)data;
	for (uint16_t i = 0; i < (DISK_BLOCK_SIZE >> 1); i++) {
		ukazatel_na_data[i] = port_word_in(0x1F0);
	}

	{
		bool disk_byl_zaneprazdnen = 0;
		if ((port_byte_in(0x1F7) & 0x80)) {
			disk_byl_zaneprazdnen = 1;
			kprint_at("DISK BSY", 1, 70);
		}
		while ((port_byte_in(0x1F7) & 0x80)) {} // nejvyssi bit je 1 pokud je disk BSY
		if (disk_byl_zaneprazdnen) { kprint_at("        ", 1, 70);}
	}

	if ((port_byte_in(0x1F7) & 0x01)) {
		kprint("chyba pri cteni LBA48: ");
		uint8_t chyba = port_byte_in(0x1F1);
		kprint(bin2a(chyba));
		kprint('\n');
	}

	return (uint8_t*)ukazatel_na_data;
}

uint8_t disk_format_zjistit() {
	uint8_t superblock[DISK_BLOCK_SIZE];
	disk_precist_sektor_LBA28(1, reinterpret_cast<uint8_t*>(&superblock));

/*	for (uint16_t i = 0; i < sizeof(superblock); i++) {
		kprint(hex2a(superblock[i]));
		kprint(' ');
	}
	kprint('\n'); */

	for (uint8_t i = 0; superblock[i] == SLAMFS_MAGICNUM[i];) {
		i++;
		if (i == sizeof(SLAMFS_MAGICNUM)) { return 1;}
	}

	/*
	 *	TODO: dalsi formaty (hlavne FAT)
	 */

	return 0;
}
