#include "jpeg_handler.h"

void writer_init(jpeg_writer* jw, const char* filename) {
    jw->fp = fopen(filename, "wb");
    jw->buffer = 0;
    jw->count = 0;
    if (jw->fp == NULL) printf("Error: Unable to open file %s\n", filename);
}

void writer_putc(jpeg_writer* jw, uint8_t byte) {
    if (jw->fp == NULL) return;

    jw->buffer |= ((uint32_t)byte << (jw->count * 8));
    jw->count++;

    if (jw->count == 4) {
        fwrite(&jw->buffer, 1, 1, jw->fp);
        jw->buffer = 0;
        jw->count = 0;
    }
}

void writer_write_array(jpeg_writer* jw, const uint8_t* data, size_t size) {
    for (size_t i = 0; i < size; i++) {
        writer_putc(jw, data[i]);
    }
}

void writer_close(jpeg_writer* jw) {
    if (jw->fp != NULL) {
        if (jw->count > 0) {
            fwrite(&jw->buffer, 1, 1, jw->fp);
        }
        fclose(jw->fp);
    }
}

void write_jpeg(const char* filename, int16_t width, int16_t height, uint8_t* huffman_data, size_t huffman_size) {
	cycle_t start, end;
	START_CYCLE_COUNT(start);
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

    jpeg_writer jw;
    writer_init(&jw, filename);
    if (jw.fp == NULL) return;

    /* StartOfImage */
    writer_putc(&jw, 0xFF);
    writer_putc(&jw, 0xD8);

    /* app0 */
    writer_putc(&jw, 0xFF);
    writer_putc(&jw, 0xE0);

    writer_putc(&jw, (16 >> 8) & 0xFF);
    writer_putc(&jw, 16 & 0xFF);

    writer_putc(&jw, 'J');
    writer_putc(&jw, 'F');
    writer_putc(&jw, 'I');
    writer_putc(&jw, 'F');
    writer_putc(&jw, 0x00);         // JFIF string end

    writer_putc(&jw, 0x01);
    writer_putc(&jw, 0x01);         // version 1.01

    writer_putc(&jw, 0x00);         // units

    writer_putc(&jw, (1 >> 8) & 0xFF); // density
    writer_putc(&jw, 1 & 0xFF);
    writer_putc(&jw, (1 >> 8) & 0xFF);
    writer_putc(&jw, 1 & 0xFF);

    writer_putc(&jw, 0x00);         // thumb w
    writer_putc(&jw, 0x00);         // thumb h

    /* dqt */
    writer_putc(&jw, 0xFF);
    writer_putc(&jw, 0xDB);
    writer_putc(&jw, (67 >> 8) & 0xFF);
    writer_putc(&jw, 67 & 0xFF);
    writer_putc(&jw, 0x00);

    // Zamjena za fwrite:
    writer_write_array(&jw, qt_array_zigzag, 64);

    /* sof0 */
    writer_putc(&jw, 0xFF);
    writer_putc(&jw, 0xC0);
    writer_putc(&jw, (11 >> 8) & 0xFF);
	writer_putc(&jw, 11 & 0xFF);
	writer_putc(&jw, 8);
	writer_putc(&jw, (height >> 8) & 0xFF);
	writer_putc(&jw, height & 0xFF);
	writer_putc(&jw, (width >> 8) & 0xFF);
	writer_putc(&jw, width & 0xFF);
	writer_putc(&jw, 1);
	writer_putc(&jw, 1);
	writer_putc(&jw, 0x11);
	writer_putc(&jw, 0);

	/* dht */
	writer_putc(&jw, 0xFF);
	writer_putc(&jw, 0xC4);

	uint8_t pom = 2 + 1 + 16 + 12;

	writer_putc(&jw, (pom >> 8) & 0xFF);
	writer_putc(&jw, pom & 0xFF);

	writer_putc(&jw, 0x00);

	writer_write_array(&jw, std_dc_lum_bits, 16);
	writer_write_array(&jw, std_dc_lum_val, sizeof(std_dc_lum_val));

	writer_putc(&jw, 0xFF);
	writer_putc(&jw, 0xC4);

	pom = 2 + 1 + 16 + sizeof(std_ac_lum_val);
	writer_putc(&jw, (pom >> 8) & 0xFF);
	writer_putc(&jw, pom & 0xFF);

	writer_putc(&jw, 0x10);
	writer_write_array(&jw, std_ac_lum_bits, 16);
	writer_write_array(&jw, std_ac_lum_val, sizeof(std_ac_lum_val));

	/* sos */
	writer_putc(&jw, 0xFF);
	writer_putc(&jw, 0xDA);

	writer_putc(&jw, (8 >> 8) & 0xFF);
	writer_putc(&jw, 8 & 0xFF);

	writer_putc(&jw, 1);

	writer_putc(&jw, 1);
	writer_putc(&jw, 0x00);

	writer_putc(&jw, 0x00);
	writer_putc(&jw, 0x3F);
	writer_putc(&jw, 0x00);

	writer_write_array(&jw, huffman_data, huffman_size);

	/* eoi */
	writer_putc(&jw, 0xFF);
	writer_putc(&jw, 0xD9);

	writer_close(&jw);

	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("\nUpisivanje fajla: ", end);
}
