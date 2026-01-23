#include "main.h"
#include "jpeg_handler.h"

#pragma section("seg_sram")
int8_t centered_greyscale[MAX_HEIGHT*MAX_WIDTH];

#pragma section("seg_sram")
uint8_t greyscale[MAX_HEIGHT*MAX_WIDTH];

void process_image(const char* filename);

int main(int argc, char* argv[]) {
	// process_image("data/landscape.bmp");
	// process_image("data/nature.bmp");
	cycle_t start, end;

	START_CYCLE_COUNT(start);
	process_image("cat2.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for cat2.bmp: ", end);

	START_CYCLE_COUNT(start);
	process_image("nature2.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for nature2.bmp: ", end);
}

void process_image(const char* filename) {
	int width, height;
	load_bmp_to_grayscale(filename, &width, &height, greyscale);

	center_greyscale(greyscale, width*height, centered_greyscale);
	
	int blocks_num_x;
	int blocks_num_y;

	block_8x8 blocks[(MAX_WIDTH+7)/8][(MAX_HEIGHT+7)/8];

	get_blocks(centered_greyscale, &blocks_num_x, &blocks_num_y, width, height, blocks);

	size_t size = 0;
	size_t block_offsets[blocks_num_x*blocks_num_y];

	int16_t compressed_stream[(MAX_WIDTH+7)/8*(MAX_HEIGHT+7)/8*64];
	process_all_blocks(blocks, blocks_num_x, blocks_num_y, &size, block_offsets, compressed_stream);

	bitstream *encoded = huffman_encode_rle_pairs(compressed_stream, block_offsets, size);

	char new_jpeg[100];
	int i;
	for(i=0;filename[i] != '\0';i++) {
		if(filename[i] != '.')
			new_jpeg[i] = filename[i];
		else break;
	}
	new_jpeg[i++] = '.';
	new_jpeg[i++] = 'j';
	new_jpeg[i++] = 'p';
	new_jpeg[i++] = 'e';
	new_jpeg[i++] = 'g';
	new_jpeg[i] = '\0';

    write_jpeg(new_jpeg, width, height, encoded->data, encoded->byte_pos);

	bitstream_destroy(encoded);
}
