#include "../inc/jpeg_compression.h"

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
