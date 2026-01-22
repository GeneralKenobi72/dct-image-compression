#include "main.h"
#include "jpeg_handler.h"

void process_image(const char* filename);

int main(int argc, char* argv[]) {
	// process_image("data/landscape.bmp");
	// process_image("data/nature.bmp");
	static float COS_TABLE[8][8];
	cycle_t start, end;

	START_CYCLE_COUNT(start);
	process_image("cat.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for nature.bmp: ", end);

	START_CYCLE_COUNT(start);
	process_image("horse4.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for nature.bmp: ", end);
}

void process_image(const char* filename) {
	int width, height;
	uint8_t* greyscale = load_bmp_to_grayscale(filename, &width, &height);
	printf("\nwidth and height of image: %d, %d\n", width, height);

	int8_t* centered_greyscale = center_greyscale(greyscale, width*height);
	free(greyscale);
	
	int blocks_num_x;
	int blocks_num_y;

	block_8x8** blocks = get_blocks(centered_greyscale, &blocks_num_x, &blocks_num_y, width, height);
	free(centered_greyscale);

	printf("%d %d\n", blocks_num_y, blocks_num_x);

	size_t size = 0;
	size_t block_offsets[blocks_num_x*blocks_num_y];

	int16_t* compressed_stream = process_all_blocks(blocks, blocks_num_x, blocks_num_y, &size, block_offsets);
	free(blocks);

	bitstream *encoded = huffman_encode_rle_pairs(compressed_stream, block_offsets, size);
	free(compressed_stream);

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

    printf("Completed writing image at %s", filename);
	bitstream_destroy(encoded);
}
