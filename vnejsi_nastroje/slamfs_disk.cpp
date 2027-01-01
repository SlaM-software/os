#include <fstream>
#include <iostream>
#include <cstdint>
#include <iomanip>
#include <vector>

#define BLOCK_SIZE 512
#define PROCENT_INODE_BLOKU 10

// CKS = cesta k souboru

#pragma pack(push, 1)
struct superblock_t {
	const uint8_t MAGICNUM[4] = {'S', 0x1a, 'M', 0xF5};
	uint32_t verze;
	uint8_t celkovy_pocet_bloku[6];
	uint8_t pocet_inode_bloku[6];
	uint8_t ukazatel_na_root_inode[6];

	uint8_t rezervovano[418];

	uint32_t pocet_bootu;
	char nazev_disku[32];
	uint8_t checksum[32];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct inode_t {
	uint8_t rezervovano[33];
	uint8_t data_blok_id[6];
		// (neprimy ukazatel)
	uint8_t velikost[6];
		// velikost v bajtech
	char pripona[4];
		/*
		 *		pokud ma presne 4 znaky, !NENI! NULL terminated
		 *		pokud je kratsi nez 4 znaky, je NULL terminated
		 */
	char nazev[12];
		/*
		 *		pokud ma presne 12 znaku, !NENI! NULL terminated
		 *		pokud je kratsi nez 12 znaku, je NULL terminated
		 */
	uint16_t opravneni;
		/*
		 *		7b:	rezervovano
		 *		1b:	vlastnik cteni
		 *		1b!	vlastnik zapis
		 *		1b!	vlastnik execute
		 *		1b!	skupina cteni
		 *		1b!	skupina zapis
		 *		1b!	skupina execute
		 *		1b!	ostatni cteni
		 *		1b!	ostatni zapis
		 *		1b!	ostatni execute
		 */
	uint8_t validni_typ_pole;
		/*
		 *		4b: rezervovano
		 *		3b: typ:
		 *			000 = soubor
		 *			001 = slozka
		 *			010 = symlink
		 *			011	.
		 *				. rezervovano
		 *			111	.
		 *		1b:	validni:
		 *			0 = invalidni
		 *			1 = validni
		 */
};
#pragma pack(pop)

#pragma pack(push, 1)
struct slozka_data_blok_t {
	uint8_t inode_id[85][6];
	uint16_t rezervovano;
};
#pragma pack(pop)

const std::string CKS_IMAGE = "/home/martin/os/bin/os-image.bin";

int s_open_err(const std::string cks) {
	std::cerr << "Chyba pri otevirani souboru " << cks << "\n";
	return 1;
}


int main(int argc, char *argv[]) {
	uint32_t velikost_image_pred_truncate;
	if (argc < 2) {
/*		std::cout << "v shell argumentu musi byt velikost image obsahujici pouze bootsector, padding a kerenl!\n";
		return 1; */

		velikost_image_pred_truncate = 17288;
	}
	else {
		velikost_image_pred_truncate = atoi(argv[1]);
	}

	std::fstream image_f(CKS_IMAGE, std::ios::binary | std::ios::in | std::ios::out | std::ios::ate);
	if (!image_f.is_open()) { return s_open_err(CKS_IMAGE);}

//	<superblock>

	std::cout << "sizeof(superblock_t): " << sizeof(superblock_t) << "\nsizeof(inode_t): " << sizeof(inode_t) << '\n';

	const uint64_t velikost_image = image_f.tellp();
	std::cout << "velikost_image_pred_truncate: " << velikost_image_pred_truncate << "\nvelikost_image: " << velikost_image << '\n';

	const uint64_t celkovy_pocet_bloku = velikost_image / BLOCK_SIZE;
	const uint64_t pocet_inode_bloku = (celkovy_pocet_bloku +PROCENT_INODE_BLOKU -1)/ PROCENT_INODE_BLOKU;
	const uint64_t ukazatel_na_root_inode = (velikost_image_pred_truncate +BLOCK_SIZE -1) /BLOCK_SIZE *BLOCK_SIZE;

	std::cout << "celkovy_pocet_bloku: " << celkovy_pocet_bloku << "\npocet_inode_bloku: " << pocet_inode_bloku << '\n';

	superblock_t superblock {
		.verze = 1,
		.pocet_bootu = 0,
		.nazev_disku = "TEST Drive SlamFS"
	};


	for (uint8_t i = 0; i < sizeof(superblock.celkovy_pocet_bloku); i++) { superblock.celkovy_pocet_bloku[i] = (celkovy_pocet_bloku >> (i *8)) & 0xFF;}
	for (uint8_t i = 0; i < sizeof(superblock.pocet_inode_bloku); i++) { superblock.pocet_inode_bloku[i] = (pocet_inode_bloku >> (i *8)) & 0xFF;}
	for (uint16_t i = 0; i < sizeof(superblock.rezervovano); i++) { superblock.rezervovano[i] = 0x00;}

	uint8_t *superblock_uint8_t = (uint8_t *)&superblock;
	uint16_t checksummed_size = (sizeof(superblock) -sizeof(superblock.checksum));
	uint8_t pocet_bajtu_na_bajt_checksum = checksummed_size / sizeof(superblock.checksum);
	for (uint8_t i = 0; i < sizeof(superblock.checksum); i++) { superblock.checksum[i] = 0x00;}
	for (uint16_t i = 0; i < sizeof(superblock.checksum); i++) {
		for (uint8_t j = 0; j < pocet_bajtu_na_bajt_checksum; j++) {
			superblock.checksum[i] ^= superblock_uint8_t[i *pocet_bajtu_na_bajt_checksum + j];
		}
	}

//	</superblock>
//	<root_inode>

	inode_t root_inode {
		.pripona = "",
		.nazev = "/",
		.opravneni = 0b0000000110110110,
		.validni_typ_pole = 0b00000011 // validni, slozka
	};

	uint8_t *root_inode_uint8_t = (uint8_t *)&root_inode;
	const uint64_t root_inode_velikost = 6; // protoze je v ni 1 soubor a ptr na jeho inode zabira 6 bajtu
	const uint64_t ukazatel_na_blok_0 = ukazatel_na_root_inode + pocet_inode_bloku;
	const uint64_t root_data_blok_id = 0;

	std::cout << "ukazatel_na_blok_0: " << ukazatel_na_blok_0 << '\n';

	for (uint8_t i = 0; i < sizeof(root_inode.velikost); i++) { root_inode.velikost[i] = (root_inode_velikost >> (i *8)) & 0xFF;}
	for (uint8_t i = 0; i < sizeof(root_inode.data_blok_id); i++) { root_inode.data_blok_id[i] = (root_data_blok_id >> (i *8)) & 0xFF;}

//	</root_inode>
//	<soubor_inode>

	inode_t soubor_inode {
		.pripona = "txt",
		.nazev = {'p', 'r', 'v', 'n', 'i', '_', 's', 'o', 'u', 'b', 'o', 'r'},
		.opravneni = 0b0000000110110110,
		.validni_typ_pole = 0b00000001 // validni, soubor
	};

	uint8_t *soubor_inode_uint8_t = (uint8_t *)&soubor_inode;

	const uint64_t soubor_inode_velikost = 46;
	const uint64_t soubor_data_blok_id = 1;

	for (uint8_t i = 0; i < sizeof(soubor_inode.velikost); i++) { soubor_inode.velikost[i] = (soubor_inode_velikost >> (i *8)) & 0xFF;}
	for (uint8_t i = 0; i < sizeof(soubor_inode.data_blok_id); i++) { soubor_inode.data_blok_id[i] = (soubor_data_blok_id >> (i *8)) & 0xFF;}

//	</soubor_inode>
//	<root_slozka>

	const uint64_t soubor_inode_id = 1;

	slozka_data_blok_t root_slozka {
		.rezervovano = 0
	};

	for (uint8_t i = 0; i < sizeof(root_slozka.inode_id[0]); i++) { root_slozka.inode_id[0][i] = (soubor_inode_id >> (i *8)) & 0xFF;}

// </root_slozka>
// <soubor_data>

	char soubor_data[512] = "Test prvniho souboru ve SlaMFS 000.000.001!";

// </soubor_data>

/*	root_inode_uint8_t[0] = 'A';
	root_inode_uint8_t[63] = 'G';

	soubor_inode_uint8_t[0] = 'P';
	soubor_inode_uint8_t[63] = 'Q';
*/
	image_f.seekp(BLOCK_SIZE);
	image_f.write(reinterpret_cast<const char *>(superblock_uint8_t), sizeof(superblock));

	std::cout << "ukazatel_na_root_inode: " << ukazatel_na_root_inode << '\n';

	image_f.seekp(ukazatel_na_root_inode);
	image_f.write(reinterpret_cast<const char *>(&root_inode), sizeof(root_inode));

	image_f.seekp(ukazatel_na_root_inode +sizeof(inode_t));
	image_f.write(reinterpret_cast<const char *>(&soubor_inode), sizeof(soubor_inode));

	image_f.seekp(ukazatel_na_blok_0);
	image_f.write(reinterpret_cast<const char *>(&root_slozka), sizeof(root_slozka));

	image_f.close();

	return 0;
}
