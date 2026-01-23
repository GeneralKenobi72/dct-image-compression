#ifndef BMP_HANDLER_H_
#define BMP_HANDLER_H_

#include "main.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#pragma pack(push, 1)

typedef struct bmp_header {
	uint16_t type; 
	uint32_t size;
	uint32_t reserved;
	uint32_t offset;
} bmp_header;

typedef struct bmp_dib_header {
	uint32_t dib_header_size;
	uint32_t image_width;
	uint32_t image_height;
	uint16_t color_planes_num;
	uint16_t bits_per_pixel;
	uint32_t comp_method; // 0 - without
	uint32_t img_size;
	uint32_t horizontal_res;
	uint32_t vertical_res;
	uint32_t colors_num;
	uint32_t important_colors_num;
} bmp_dib_header;

#pragma pack(pop)

/* Byte Reader Helper
 * This structure keeps track of the 32-bit words we read from the file
 */
typedef struct {
    FILE *f;
    uint32_t current_word; // The current 32-bit chunk
    int bytes_left_in_word; // How many bytes are left in this chunk (0-4)
    int file_ended;
} byte_stream;

void init_byte_stream(byte_stream *bs, FILE *f);

/* Get exactly one byte (0-255)
 * Automatically reads a new 32-bit word from file when needed
 */
int get_next_byte(byte_stream *bs);

/* Returned data has to be freed */
void load_bmp_to_grayscale(const char* filename, int* width, int* height, uint8_t* grayscale);

#endif
