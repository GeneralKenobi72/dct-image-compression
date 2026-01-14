#ifndef JPEG_COMPRESSION
#define JPEG_COMPRESSION

#include "main.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "../inc/main.h"
#include <math.h>

typedef struct {
	int8_t data[8][8];
} block_8x8;

int8_t* center_greyscale(uint8_t* greyscale, int data_size);
block_8x8** get_blocks(int8_t* centered, int* blocks_num_x, int* blocks_num_y, int width, int height);
void dct_on_block(int8_t input[8][8], float output[8][8]);

#endif
