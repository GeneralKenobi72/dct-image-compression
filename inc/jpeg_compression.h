#ifndef JPEG_COMPRESSION
#define JPEG_COMPRESSION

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

void quantize_block(float input[8][8], int16_t output[8][8]);

void zigzag_block(int16_t block[8][8], int16_t *output);

int16_t* dc_ac_coding(int16_t* input, int16_t* prev_dc, int16_t *coded_size);

void process_block(block_8x8* block, int16_t** output, int16_t* prev_dc, int16_t* new_dc, int16_t* coded_size);


/* Returns all block processed in a single
 * array, not coded */
int16_t* process_all_blocks(block_8x8** blocks, uint8_t blocks_num_x, uint8_t blocks_num_y, uint16_t* size, size_t* blocks_offsets);

#endif
