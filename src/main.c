#include "../inc/main.h"
#include "../inc/jpeg_compression.h"

int main(int argc, char* argv[]) {
	int width, height;
	uint8_t* greyscale = load_bmp_to_grayscale("data/greyscale_test.bmp", &width, &height);
	printf("width and height of image: %d, %d\n", width, height);

	int8_t* centered_greyscale = center_greyscale(greyscale, width*height);
	free(greyscale);
	
	int blocks_num_x;
	int blocks_num_y;
	block_8x8** blocks = get_blocks(centered_greyscale, &blocks_num_x, &blocks_num_y, width, height);
	free(centered_greyscale);

	/* code using blocks goes here */

	free(blocks);
	return 0;
}
