#include "../inc/main.h"
#include "../inc/jpeg_compression.h"

int main(int argc, char* argv[]) {
	int width, height;
	uint8_t* greyscale = load_bmp_to_grayscale("data/cat2.bmp", &width, &height);
	printf("width and height of image: %d, %d\n", width, height);

	int8_t* centered_greyscale = center_greyscale(greyscale, width*height);
	free(greyscale);
	
	int blocks_num_x;
	int blocks_num_y;

	block_8x8** blocks = get_blocks(centered_greyscale, &blocks_num_x, &blocks_num_y, width, height);
	free(centered_greyscale);

	uint16_t size = 0;
	size_t block_offsets[blocks_num_x*blocks_num_y];

	int16_t* compressed_stream = process_all_blocks(blocks, blocks_num_x, blocks_num_y, &size, block_offsets);

	for(int i=0;i<size;i++) {
		printf("%d ", compressed_stream[i]);
	}

	free(compressed_stream);
	free(blocks);
	return 0;
}
