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

typedef struct pixel {
	uint16_t red;
	uint16_t green;
	uint16_t blue;
} pixel;

/* User has to free returned data */
uint8_t* load_bmp_to_grayscale(const char* filename, int* width, int* height);
uint8_t* flip_greyscale(uint8_t* greyscale, int widht, int height);

#endif
