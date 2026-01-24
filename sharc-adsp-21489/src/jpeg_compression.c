#include "jpeg_compression.h"

uint8_t quantization_matrix[64] = {
	16, 11, 10, 16, 24, 40, 51, 61,
    12, 12, 14, 19, 26, 58, 60, 55,
    14, 13, 16, 24, 40, 57, 69, 56,
    14, 17, 22, 29, 51, 87, 80, 62,
    18, 22, 37, 56, 68, 109, 103, 77,
    24, 35, 55, 64, 81, 104, 113, 92,
    49, 64, 78, 87, 103, 121, 120, 101,
    72, 92, 95, 98, 112, 100, 103, 99
};

uint8_t quantization_matrix_zigzag[64] = {
	16, 11, 12, 14, 12, 10, 16, 14,
    13, 14, 18, 17, 16, 19, 24, 40,
    26, 24, 22, 22, 24, 49, 35, 37,
    29, 40, 58, 51, 61, 60, 57, 51,
    56, 55, 64, 72, 92, 78, 64, 68,
    87, 69, 55, 56, 80, 109, 81, 87,
    95, 98, 103, 104, 103, 62, 77, 113,
    121, 112, 100, 120, 92, 101, 103, 99
};


float quantization_matrix_recip[64] = {
	0.062500, 0.090909, 0.100000, 0.062500, 0.041667, 0.025000, 0.019608, 0.016393,
	0.083333, 0.083333, 0.071429, 0.052632, 0.038462, 0.017241, 0.016667, 0.018182,
	0.071429, 0.076923, 0.062500, 0.041667, 0.025000, 0.017544, 0.014493, 0.017857,
	0.071429, 0.058824, 0.045455, 0.034483, 0.019608, 0.011494, 0.012500, 0.016129,
	0.055556, 0.045455, 0.027027, 0.017857, 0.014706, 0.009174, 0.009709, 0.012987,
	0.041667, 0.028571, 0.018182, 0.015625, 0.012346, 0.009615, 0.008850, 0.010870,
	0.020408, 0.015625, 0.012821, 0.011494, 0.009709, 0.008264, 0.008333, 0.009901,
	0.013889, 0.010870, 0.010526, 0.010204, 0.008929, 0.010000, 0.009709, 0.010101,
};

static float COS_TABLE[8][8] = {
	{1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000, 1.000000},
	{0.980785, 0.831470, 0.555570, 0.195090, -0.195090, -0.555570, -0.831470, -0.980785},
	{0.923880, 0.382683, -0.382684, -0.923880, -0.923880, -0.382683, 0.382684, 0.923880},
	{0.831470, -0.195090, -0.980785, -0.555570, 0.555570, 0.980785, 0.195090, -0.831470},
	{0.707107, -0.707107, -0.707107, 0.707107, 0.707107, -0.707107, -0.707107, 0.707107},
	{0.555570, -0.980785, 0.195090, 0.831469, -0.831470, -0.195090, 0.980785, -0.555571},
	{0.382683, -0.923880, 0.923880, -0.382684, -0.382683, 0.923879, -0.923880, 0.382684},
	{0.195090, -0.555570, 0.831469, -0.980785, 0.980785, -0.831470, 0.555571, -0.195092}
};

const float alpha[8] = {
		0.7071068f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
};

/* DC Luminance: Number of codes for each bit length (1-16 bits) */
const uint8_t std_dc_lum_bits[16] = {
    0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0
};

/* DC Luminance: Values for each code */
const uint8_t std_dc_lum_val[12] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11
};

/* AC Luminance: Number of codes for each bit length */
const uint8_t std_ac_lum_bits[16] = {
    0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7d
};

/* AC Luminance: Values for each code (162 values total) */
const uint8_t std_ac_lum_val[162] = {
    0x01, 0x02, 0x03, 0x00, 0x04, 0x11, 0x05, 0x12,
    0x21, 0x31, 0x41, 0x06, 0x13, 0x51, 0x61, 0x07,
    0x22, 0x71, 0x14, 0x32, 0x81, 0x91, 0xa1, 0x08,
    0x23, 0x42, 0xb1, 0xc1, 0x15, 0x52, 0xd1, 0xf0,
    0x24, 0x33, 0x62, 0x72, 0x82, 0x09, 0x0a, 0x16,
    0x17, 0x18, 0x19, 0x1a, 0x25, 0x26, 0x27, 0x28,
    0x29, 0x2a, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39,
    0x3a, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49,
    0x4a, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59,
    0x5a, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69,
    0x6a, 0x73, 0x74, 0x75, 0x76, 0x77, 0x78, 0x79,
    0x7a, 0x83, 0x84, 0x85, 0x86, 0x87, 0x88, 0x89,
    0x8a, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97, 0x98,
    0x99, 0x9a, 0xa2, 0xa3, 0xa4, 0xa5, 0xa6, 0xa7,
    0xa8, 0xa9, 0xaa, 0xb2, 0xb3, 0xb4, 0xb5, 0xb6,
    0xb7, 0xb8, 0xb9, 0xba, 0xc2, 0xc3, 0xc4, 0xc5,
    0xc6, 0xc7, 0xc8, 0xc9, 0xca, 0xd2, 0xd3, 0xd4,
    0xd5, 0xd6, 0xd7, 0xd8, 0xd9, 0xda, 0xe1, 0xe2,
    0xe3, 0xe4, 0xe5, 0xe6, 0xe7, 0xe8, 0xe9, 0xea,
    0xf1, 0xf2, 0xf3, 0xf4, 0xf5, 0xf6, 0xf7, 0xf8,
    0xf9, 0xfa
};
int total_blk_loading = 0;
void get_blocks(int8_t* centered, int *blocks_num_x, int *blocks_num_y, int width, int height, block_8x8 blocks[(MAX_WIDTH+7)/8][(MAX_HEIGHT+7)/8]) {
	cycle_t start, end;
	START_CYCLE_COUNT(start);
	*blocks_num_x = (width + 7) / 8;   // 78 columns
    *blocks_num_y = (height + 7) / 8;  // 78 rows

    for (int row = 0; row < *blocks_num_y; row++) {
        for (int col = 0; col < *blocks_num_x; col++) {
            block_8x8* block = &blocks[row][col];
            for(int y = 0; y < 8; y++) {

                for(int x = 0; x < 8; x++) {
                    int img_x = col * 8 + x;
                    int img_y = row * 8 + y;

					if (img_x >= width) img_x = width - 1;
        			if (img_y >= height) img_y = height - 1;

                    int img_index = img_y * width + img_x;
                    block->data[y][x] = centered[img_index];
                }
            }
        }
    }
    STOP_CYCLE_COUNT(end, start);
    total_blk_loading += end;
}

void center_greyscale(uint8_t* greyscale, int data_size, int8_t* centered_greyscale) {
	#pragma SIMD_for
	for(int i=0;i<data_size;i++) {
		int pixel_val = greyscale[i];
		centered_greyscale[i] = (int8_t)(pixel_val - 128);
	}

}
int total_dct = 0;
void dct_on_block(int8_t input[8][8], float output[8][8]) {

	cycle_t start, end;
	START_CYCLE_COUNT(start);

	float temp[8][8];

	for (int y = 0; y < 8; y++) {
	    for (int u = 0; u < 8; u++) {
	        float sum = 0.0f;

	        #pragma loop_count(8)
	        for (int x = 0; x < 8; x++) {
	            sum += input[y][x] * COS_TABLE[u][x];
	        }
//	        sum += input[y][0] * COS_TABLE[u][0] + input[y][1] * COS_TABLE[u][1] + input[y][2] * COS_TABLE[u][2] +
//	        		input[y][3] * COS_TABLE[u][3] + input[y][4] * COS_TABLE[u][4] + input[y][5] * COS_TABLE[u][5] +
//					input[y][6] * COS_TABLE[u][6] + input[y][7] * COS_TABLE[u][7];

	        temp[u][y] = sum;
	    }
	}

	for (int u = 0; u < 8; u++) {
	    float au = alpha[u];

	    for (int v = 0; v < 8; v++) {
	        float sum = 0.0f;
	        float av = alpha[v];

	        #pragma loop_count(8)
	        for (int y = 0; y < 8; y++) {
	            sum += temp[u][y] * COS_TABLE[v][y];
	        }
//	        sum += temp[u][0] * COS_TABLE[v][0] + temp[u][1] * COS_TABLE[v][1] + temp[u][2] * COS_TABLE[v][2] +
//	        		temp[u][3] * COS_TABLE[v][3] + temp[u][4] * COS_TABLE[v][4] + temp[u][5] * COS_TABLE[v][5] +
//					temp[u][6] * COS_TABLE[v][6] + temp[u][7] * COS_TABLE[v][7];

	        output[v][u] = 0.25f * au * av * sum;
	    }
	}

    STOP_CYCLE_COUNT(end, start);
    total_dct += end;
}

void quantize_block(float input[8][8], int16_t output[8][8]) {
	float* in_ptr = (float*)input;
	int16_t *out_ptr = (int16_t*)output;

	#pragma SIMD_for
	for(int i=0;i<64;i++) {
		float temp = in_ptr[i] * quantization_matrix_recip[i];
		float rounded = temp + copysignf(0.5f, temp);
		out_ptr[i] = (int16_t)rounded;
	}
}

void zigzag_block(int16_t input[8][8], int16_t* output) {
	int k=0;

	for (int s = 0; s <= 2 * (8 - 1); s++) {

        if (s % 2 == 0) {
            for (int i = (s < 8 ? s : 8 - 1); i >= 0; i--) {
                int j = s - i;
                if (j >= 0 && j < 8) {
                    output[k] = input[i][j];
					k++;
				}
            }
        } else {
            for (int j = (s < 8 ? s : 8 - 1); j >= 0; j--) {
                int i = s - j;
                if (i >= 0 && i < 8) {
                    output[k] = input[i][j];
					k++;
				}
            }
        }
    }
}

void dc_ac_coding(int16_t* input, int16_t* prev_dc, int* coded_size, int16_t* output) {
    int16_t temp_output[256];
    int16_t current_dc = input[0];
    temp_output[0] = current_dc - *prev_dc;
    *prev_dc = current_dc;

    int index = 1;
    int16_t run = 0;

    for(int i = 1; i < 64; i++) {
        if(expected_true(input[i] == 0))
            run++;
        else {
            temp_output[index++] = run;
            temp_output[index++] = input[i];
            run = 0;
        }
    }

    temp_output[index] = -1; // EOB
    *coded_size = index + 1;

    memcpy(output, temp_output, sizeof(int16_t) * (*coded_size));
}

void process_block(block_8x8* block, int16_t* output, int16_t* prev_dc, int16_t* new_dc, int* coded_size) {
    float dct_out[8][8];
    dct_on_block(block->data, dct_out);

    int16_t quantize_out[8][8];
    quantize_block(dct_out, quantize_out);

    int16_t zigzag_out[64];
    zigzag_block(quantize_out, zigzag_out);

    int diff = zigzag_out[0] - *prev_dc;

    if (diff > 2047) {
        zigzag_out[0] = *prev_dc + 2047;
    } else if (diff < -2047) {
        zigzag_out[0] = *prev_dc - 2047;
    }

	for (int i = 1; i < 64; i++) {
        if (zigzag_out[i] > 1023) {
            zigzag_out[i] = 1023;
        } else if (zigzag_out[i] < -1023) {
            zigzag_out[i] = -1023;
        }
    }

	dc_ac_coding(zigzag_out, prev_dc, coded_size, output);
}

void process_all_blocks(block_8x8 blocks[(MAX_WIDTH+7)/8][(MAX_HEIGHT+7)/8], int blocks_num_x, int blocks_num_y, size_t* size, size_t* block_offsets, int16_t* compressed_stream) {
	size_t num_blocks = (size_t)blocks_num_x * blocks_num_y;
    uint32_t stream_pos = 0;
    int16_t prev_dc = 0;
    int16_t new_dc = 0;

	int block_idx;

    for (int row = 0; row < blocks_num_y; row++) {
        for (int col = 0; col < blocks_num_x; col++) {
            block_idx = row * blocks_num_x + col;
            block_offsets[block_idx] = stream_pos;

            int16_t block_out[64]={0};
            int coded_size = 0;

            process_block(&blocks[row][col], block_out, &prev_dc, &new_dc, &coded_size);
#pragma SIMD_for
            for (int i = 0; i < coded_size; i++) {
                compressed_stream[stream_pos++] = block_out[i];
            }
            free(block_out);
        }
    }

    turn_led_on(6);

    *size = stream_pos;
    PRINT_CYCLES("\nTotal dct cycles: ", total_dct);
    PRINT_CYCLES("\nTotal block loading cycles: ", total_blk_loading);
    total_dct = 0;
    total_blk_loading = 0;
}

void generate_huffman_table(const uint8_t *bits, const uint8_t *vals, huffman_code *table, int table_size) {
	int p = 0;
    uint16_t code = 0;

    memset(table, 0, table_size * sizeof(huffman_code));

    for (int i = 0; i < 16; i++) {
        int num_codes = bits[i];
        for (int j = 0; j < num_codes; j++) {
            if (p < table_size) {
                uint8_t symbol = vals[p];
                if (symbol < table_size) {
                    table[symbol].code = code;
                    table[symbol].length = i + 1;
                }
                code++;
                p++;
            }
        }
        code <<= 1;
    }
}

bitstream* bitstream_create(size_t initial_capacity) {
    bitstream *bs = (bitstream*)malloc(sizeof(bitstream));
    bs->data = (uint8_t*)calloc(initial_capacity, 1);
    bs->byte_pos = 0;
    bs->bit_pos = 0;
    bs->capacity = initial_capacity;
	bs->data[0] = 0x00;
    return bs;
}

void bitstream_destroy(bitstream *bs) {
    free(bs->data);
    free(bs);
}

void bitstream_ensure_capacity(bitstream *bs, size_t additional_bytes) {
	size_t needed = bs->byte_pos + additional_bytes + 10; // +10 safety buffer
    if (needed > bs->capacity) {
        size_t new_capacity = needed * 2;
        uint8_t *new_data = realloc(bs->data, new_capacity);

        if (!new_data) {
			printf("Error: Failed to allocate data");
             return;
        }

        // Zero out the newly allocated memory
        memset(new_data + bs->capacity, 0, new_capacity - bs->capacity);

        bs->data = new_data;
        bs->capacity = new_capacity;
    }
}

void bitstream_write_bits(bitstream *bs, uint16_t bits, uint8_t length) {
    bitstream_ensure_capacity(bs, (length + 7) / 8 + 2);

    for (int i = length - 1; i >= 0; i--) {
        uint8_t bit = (bits >> i) & 1;
        bs->data[bs->byte_pos] |= (bit << (7 - bs->bit_pos));
        bs->bit_pos++;

        if (bs->bit_pos == 8) {
            if (bs->data[bs->byte_pos] == 0xFF) {
                bs->byte_pos++;
                bs->data[bs->byte_pos] = 0x00;
            }
            bs->byte_pos++;
            bs->bit_pos = 0;

			if (bs->byte_pos < bs->capacity) {
                bs->data[bs->byte_pos] = 0x00;
            }
        }
    }
}

void bitstream_flush(bitstream *bs) {
    if (bs->bit_pos > 0) {
        while (bs->bit_pos < 8) {
            bs->data[bs->byte_pos] |= (1 << (7 - bs->bit_pos));
            bs->bit_pos++;
        }
        if (bs->data[bs->byte_pos] == 0xFF) {
            bs->byte_pos++;
            bs->data[bs->byte_pos] = 0x00;
        }
        bs->byte_pos++;
        bs->bit_pos = 0;
    }
}

uint8_t get_category(int16_t value) {
    value = (value < 0) ? (value*-1) : value;
    uint8_t cat = 0;
    while (value > 0) {
        value >>= 1;
        cat++;
    }

	if(cat>15) {
		printf("Error: Category %d exceeds maximum (15) for value!\n", cat);
		return 15;
	}
    return cat;
}

uint16_t get_amplitude(int16_t value, uint8_t category) {
    if (value >= 0) {
        return value;
    } else {
        // Negative: return value - 1 in 'category' bits
        return (1 << category) + value - 1;
    }
}

bitstream* huffman_encode_rle_pairs(int16_t *rle_stream, size_t* blocks_offsets, size_t stream_length) {
    huffman_code dc_table[256];
    huffman_code ac_table[256];

	int curr_offset=0;

    generate_huffman_table(std_dc_lum_bits, std_dc_lum_val, dc_table, 256);
    generate_huffman_table(std_ac_lum_bits, std_ac_lum_val, ac_table, 256);

    bitstream *bs = bitstream_create(512);

    size_t i = 0;

    while (i < stream_length) {
        // Read DC coefficient
        int16_t dc = rle_stream[i++];

        // Encode DC
        uint8_t dc_cat = get_category(dc);
        if (dc_table[dc_cat].length > 0) {
            bitstream_write_bits(bs, dc_table[dc_cat].code, dc_table[dc_cat].length);
        }
        if (dc_cat > 0) {
            uint16_t dc_amp = get_amplitude(dc, dc_cat);
            bitstream_write_bits(bs, dc_amp, dc_cat);
        }

        // Read AC coefficients as (run, value) pairs until -1
        while (rle_stream[i] != -1 && i < stream_length) {
            int16_t run = rle_stream[i++];
            if (i >= stream_length) break;

            int16_t value = rle_stream[i++];

            // Handle runs >= 16 by emitting ZRL (0xF0) symbols
            while (run >= 16) {
                // ZRL = (15, 0) = symbol 0xF0
                bitstream_write_bits(bs, ac_table[0xF0].code, ac_table[0xF0].length);
                run -= 16;
            }

            // Encode (run, value)
            uint8_t cat = get_category(value);
            uint8_t symbol = (run << 4) | cat;

            if (ac_table[symbol].length > 0) {
                bitstream_write_bits(bs, ac_table[symbol].code, ac_table[symbol].length);
            }

            uint16_t amp = get_amplitude(value, cat);
            bitstream_write_bits(bs, amp, cat);
        }

		curr_offset++;

        // Write EOB (0x00)
        bitstream_write_bits(bs, ac_table[0x00].code, ac_table[0x00].length);

        // Skip -1 marker
        if (i < stream_length && rle_stream[i] == -1) {
            i++;
        }
    }

    bitstream_flush(bs);

    return bs;
}
