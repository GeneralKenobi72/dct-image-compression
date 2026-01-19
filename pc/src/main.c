#include "../inc/main.h"
#include "../inc/jpeg_handler.h"

void process_image(const char* filename);

int main(int argc, char* argv[]) {
	process_image("../assets/landscape.bmp");
	process_image("../assets/nature.bmp");
	process_image("../assets/cat.bmp");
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

	int16_t* compressed_stream = process_all_blocks(blocks, blocks_num_x, blocks_num_y, &size);
	free(blocks);

	bitstream *encoded = huffman_encode_rle_pairs(compressed_stream, size);
	free(compressed_stream);

	char new_jpeg[100];
	int i = 0;
	int slashes = 2;
	while(slashes) {
		if(filename[i] == '/')
			slashes--;
		i++;
	}
	int j=0;
	for(;filename[i] != '\0';i++) {
		if(filename[i] != '.')
			new_jpeg[j++] = filename[i];
		else break;
	}
	new_jpeg[j++] = '.';
	new_jpeg[j++] = 'j';
	new_jpeg[j++] = 'p';
	new_jpeg[j++] = 'e';
	new_jpeg[j++] = 'g';
	char output[100] = "output/";

	strcat(output, new_jpeg);
	strcat(output, "\0");

	printf("%s\n", new_jpeg);

    write_jpeg(output, width, height, encoded->data, encoded->byte_pos);

	memset(new_jpeg, 0, 100);

	bitstream_destroy(encoded);
}
