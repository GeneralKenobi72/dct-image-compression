#ifndef JPEG_COMPRESSION
#define JPEG_COMPRESSION

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "main.h"
#include <string.h>
#include <math.h>

#define MAX_HEIGHT 180
#define MAX_WIDTH 120
#define M_PI 3.14159265358979323846

typedef struct {
	int8_t data[8][8];
} block_8x8;

typedef struct {
    uint16_t code;      // Huffman code
    uint8_t length;     // Code length in bits
} huffman_code;

typedef struct {
    uint8_t *data;      // Output bitstream
    size_t byte_pos;    // Current byte position
    uint8_t bit_pos;    // Current bit position (0-7)
    size_t capacity;    // Allocated capacity
} bitstream;

extern uint8_t quantization_matrix_zigzag[64];
extern const uint8_t std_dc_lum_bits[16];

/* DC Luminance: Values for each code */
extern const uint8_t std_dc_lum_val[12];

/* AC Luminance: Number of codes for each bit length */
extern const uint8_t std_ac_lum_bits[16];

/* AC Luminance: Values for each code (162 values total) */
extern const uint8_t std_ac_lum_val[162];

void center_greyscale(uint8_t* greyscale, int data_size, int8_t* centered_grayscale);

void get_blocks(int8_t* centered, int* blocks_num_x, int* blocks_num_y, int width, int height, block_8x8 blocks[(MAX_WIDTH+7)/8][(MAX_HEIGHT+7)/8]);

void dct_on_block(int8_t input[8][8], float output[8][8]);

void quantize_block(float input[8][8], int16_t output[8][8]);

void zigzag_block(int16_t block[8][8], int16_t *output);

void dc_ac_coding(int16_t* input, int16_t* prev_dc, int *coded_size, int16_t* output);

void process_block(block_8x8* block, int16_t* output, int16_t* prev_dc, int16_t* new_dc, int* coded_size);

void process_all_blocks(block_8x8 blocks[(MAX_WIDTH+7)/8][(MAX_HEIGHT+7)/8], int blocks_num_x, int blocks_num_y, size_t* size, size_t* blocks_offsets, int16_t* compressed_stream);

void generate_huffman_table(const uint8_t *bits, const uint8_t *vals, huffman_code *table, int table_size);

bitstream* bitstream_create(size_t initial_capacity);

void bitstream_destroy(bitstream *bs);

void bitstream_ensure_capacity(bitstream *bs, size_t additional_bytes);

/* Write bits to stream */
void bitstream_write_bits(bitstream *bs, uint16_t bits, uint8_t length);

/* Flush remaining bits (pad with 1s) */
void bitstream_flush(bitstream *bs);

/* Get category (number of bits needed) for a coefficient value */
uint8_t get_category(int16_t value);

/* Get amplitude bits for a value in given category */
uint16_t get_amplitude(int16_t value, uint8_t category);

void encode_dc_coefficient(bitstream *bs, int16_t dc_diff, huffman_code *dc_table);

void encode_ac_coefficients(bitstream *bs, int16_t *ac_values, huffman_code *ac_table);

bitstream* huffman_encode_rle_pairs(int16_t *rle_stream, size_t* blocks_offsets, size_t stream_length);

#endif
