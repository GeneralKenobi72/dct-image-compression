#include "../inc/jpeg_handler.h"

void write_jpeg(const char* filename, int16_t width, int16_t height, uint8_t* huffman_data, size_t huffman_size) {
	const uint8_t qt_array_zigzag[64] = {
    	16, 11, 12, 14, 12, 10, 16, 14,
    	13, 14, 18, 17, 16, 19, 24, 40,
    	26, 24, 22, 22, 24, 49, 35, 37,
    	29, 40, 58, 51, 61, 60, 57, 51,
    	56, 55, 64, 72, 92, 78, 64, 68,
    	87, 69, 55, 56, 80, 109, 81, 87,
    	95, 98, 103, 104, 103, 62, 77, 113,
    	121, 112, 100, 120, 92, 101, 103, 99
	};

	FILE* fptr = fopen(filename, "wb");

	if(fptr == NULL) {
		printf("Error: Unable to open file");
		return;
	}

	/* StartOfImage */
	fputc(0xFF, fptr);
	fputc(0xD8, fptr);

	/* app0 */
	fputc(0xFF, fptr);
    fputc(0xE0, fptr);

	fputc((16 >> 8) & 0xFF, fptr);
	fputc(16&0xFF, fptr);

    fputc('J', fptr);
    fputc('F', fptr);
    fputc('I', fptr);
    fputc('F', fptr);
    fputc(0x00, fptr);         // Write 'JFIF' ending with 0x00

    fputc(0x01, fptr);
    fputc(0x01, fptr);         // version: 1.01

    fputc(0x00, fptr);         // ones (0 = none)

	fputc((1 >> 8) & 0xFF, fptr);
	fputc(1&0xFF, fptr);
	fputc((1 >> 8) & 0xFF, fptr);
	fputc(1&0xFF, fptr);

    fputc(0x00, fptr);         // thumbnail width (0 = no thumbnail)
    fputc(0x00, fptr);         // thumbnail height (0 = no thumbnail)
	
	/* dqt */
	fputc(0xFF, fptr);
	fputc(0xDB, fptr);
	fputc((67 >> 8) & 0xFF, fptr);
	fputc(67&0xFF, fptr);
	fputc(0x00, fptr);
	fwrite(qt_array_zigzag, 1, 64, fptr);

	/* sof0 */
	fputc(0xFF, fptr);
	fputc(0xC0, fptr);
	fputc((11 >> 8) & 0xFF, fptr);
	fputc(11&0xFF, fptr);
	fputc(8, fptr);
	fputc((height >> 8) & 0xFF, fptr);
	fputc(height&0xFF, fptr);
	fputc((width >> 8) & 0xFF, fptr);
	fputc(width&0xFF, fptr);
	fputc(1, fptr);
	fputc(1, fptr);
	fputc(0x11, fptr);
	fputc(0, fptr);

	/* dht */

	fputc(0xFF, fptr);
	fputc(0xC4, fptr);
	uint8_t pom = 2+1+16+sizeof(std_dc_lum_val);

	fputc((pom >> 8) & 0xFF, fptr);
	fputc(pom&0xFF, fptr);

	fputc(0x00, fptr);

	fwrite(std_dc_lum_bits, 1, 16, fptr);
	fwrite(std_dc_lum_val, 1, sizeof(std_dc_lum_val), fptr);

	fputc(0xFF, fptr);
    fputc(0xC4, fptr);

	pom = 2 + 1 + 16 + sizeof(std_ac_lum_val);
	fputc((pom >> 8) & 0xFF, fptr);
	fputc(pom&0xFF, fptr);

	fputc(0x10, fptr);
	fwrite(std_ac_lum_bits, 1, 16, fptr);
	fwrite(std_ac_lum_val, 1, sizeof(std_ac_lum_val), fptr);

	/* sos */
	fputc(0xFF, fptr);
    fputc(0xDA, fptr); // SOS marker

	fputc((8 >> 8) & 0xFF, fptr);
	fputc(8&0xFF, fptr);

    fputc(1, fptr);

    fputc(1, fptr);
    fputc(0x00, fptr);

    fputc(0x00, fptr);
    fputc(0x3F, fptr);
    fputc(0x00, fptr);

	/* processed data */

	fwrite(huffman_data, 1, huffman_size, fptr);

	/* eoi */
	fputc(0xFF, fptr);
	fputc(0xD9, fptr);

	fclose(fptr);
}
