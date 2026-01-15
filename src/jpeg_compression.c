#include "../inc/jpeg_compression.h"

int8_t quantization_matrix[8][8] = {
	{16, 11, 10, 16, 24, 40, 51, 61},
	{12, 12, 14, 19, 26, 58, 60, 55},
	{14, 13, 16, 24, 40, 57, 69, 56},
	{14, 17, 22, 29, 51, 87, 80, 62},
	{18, 22, 37, 56, 68, 109, 103, 77},
	{24, 35, 55, 64, 81, 104, 113, 92},
	{49, 64, 78, 87, 103, 121, 120, 101},
	{72, 92, 95, 98, 112, 100, 103, 99}
};

/* TODO: image wont always be power of 8x8 */
block_8x8** get_blocks(int8_t* centered, int *blocks_num_x, int *blocks_num_y, int width, int height) {
	*blocks_num_x = width / 8;	
	*blocks_num_y = height / 8;	

	block_8x8** blocks = (block_8x8**)malloc(*blocks_num_x * sizeof(block_8x8*));
	for(int i=0;i<*blocks_num_y;i++) {
		blocks[i] = (block_8x8*)malloc(*blocks_num_x * sizeof(block_8x8));
	}

	for (int i = 0; i < *blocks_num_y; i++) {
        for (int j = 0; j < *blocks_num_x; j++) {
			block_8x8* block = &blocks[i][j];

			for(int y=0;y<8;y++) {
				for(int x=0;x<8;x++) {
					int img_x = j*8 + x;
					int img_y = i*8 + y;
					int img_index = img_y*width + img_x;

					block->data[y][x] = centered[img_index];
				}
			}
		}
	}

	return blocks;
}

int8_t* center_greyscale(uint8_t* greyscale, int data_size) {
	int8_t* centered_greyscale = (int8_t*)malloc(data_size);

	for(int i=0;i<data_size;i++) {
		centered_greyscale[i] = greyscale[i] - 128;
	}

	return centered_greyscale;
}

void dct_on_block(int8_t input[8][8], float output[8][8]) {
	static float COS_TABLE[8][8];

	for (int u = 0; u < 8; u++) {
    	for (int x = 0; x < 8; x++) {
        	COS_TABLE[u][x] =
            	cosf((2.0f * x + 1.0f) * u * M_PI / 16.0f);
    	}
	}

    const float alpha[8] = {
        1.0f / sqrtf(2.0f),
        1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f
    };

    for (int u = 0; u < 8; u++) {
        for (int v = 0; v < 8; v++) {
            float sum = 0.0f;

            for (int x = 0; x < 8; x++) {
                float cos_ux = COS_TABLE[u][x];

                for (int y = 0; y < 8; y++) {
                    float cos_vy = COS_TABLE[v][y];

                    sum += (float)input[y][x] * cos_ux * cos_vy;
                }
            }

            output[v][u] = 0.25f * alpha[u] * alpha[v] * sum;
        }
    }
}

void quantize_block(float input[8][8], int16_t output[8][8]) {
	for(int i=0;i<8;i++) {
		for(int j=0;j<8;j++) {
			output[i][j] = input[i][j]/quantization_matrix[i][j];
		}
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

int16_t* dc_ac_coding(int16_t* input, int16_t *prev_dc, int16_t* coded_size) {
	int16_t temp_output[64];
	int size = 0;

	temp_output[0] = input[0] - *prev_dc;
	int index=1;
	size++;

	int run = 0;
	for(int i=1;i<64;i++) {
		if(input[i] == 0)
			run++;
		else {
			temp_output[index++] = run;
			temp_output[index++] = input[i];
			run = 0;
		}
	}
	temp_output[index] = -1; // EOB
	size = index+1;
	*coded_size = size;

	int16_t* output = (int16_t*)malloc(sizeof(int16_t)*size);
	for(int i=0;i<size;i++) {
		output[i] = temp_output[i];
	}

	return output;
}

void process_block(block_8x8* block, int16_t** output, int16_t* prev_dc, int16_t* new_dc, int16_t* coded_size) {
	float dct_out[8][8];
	dct_on_block(block->data, dct_out);

	int16_t quantize_out[8][8];
	quantize_block(dct_out, quantize_out);

	int16_t* zigzag_out = (int16_t*)malloc(64 * sizeof(int16_t));
	zigzag_block(quantize_out, zigzag_out);

	*new_dc = zigzag_out[0];

	for(int i=0;i<8;i++) {
		for(int j=0;j<8;j++)
			printf("%d ", zigzag_out[i*8+j]);
		printf("\n");
	}

	*output = dc_ac_coding(zigzag_out, prev_dc, coded_size);

	free(zigzag_out);
}

int16_t* process_all_blocks(block_8x8** blocks, uint8_t blocks_num_x, uint8_t blocks_num_y, uint16_t* size, size_t* block_offsets) {
	int16_t num_blocks = (blocks_num_x) * (blocks_num_y);
	int16_t* compressed_stream = malloc(num_blocks * 64);
	size_t stream_pos = 0;

	int16_t prev_dc = 0;
	int16_t new_dc = 0;

	for (int i=0; i<blocks_num_x; i++) {
		for(int j=0;j<blocks_num_y;j++) {
			block_offsets[i*blocks_num_x+j] = stream_pos;
			int16_t* block_out = (int16_t*)malloc(64 * sizeof(int16_t));
			int16_t coded_size = 0;
	
			process_block(&blocks[i][j], &block_out, &prev_dc, &new_dc, &coded_size);

			prev_dc = new_dc;
	
			// append to global stream
			for (int i=0; i<coded_size; i++) {
				compressed_stream[stream_pos++] = block_out[i];
			}
			free(block_out);
			*size = stream_pos;
		}
	}

	return compressed_stream;
}
