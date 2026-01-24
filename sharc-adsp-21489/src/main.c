#include "main.h"
#include "jpeg_handler.h"

#pragma section("seg_sram")
int8_t centered_greyscale[MAX_HEIGHT*MAX_WIDTH];

#pragma section("seg_sram")
uint8_t greyscale[MAX_HEIGHT*MAX_WIDTH];

int main(int argc, char* argv[]) {
	// process_image("data/landscape.bmp");
	// process_image("data/nature.bmp");

	cycle_t start, end;
	init_leds();

	START_CYCLE_COUNT(start);
	process_image("horse4.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for horse4.bmp: ", end);

	off_all_leds();

	START_CYCLE_COUNT(start);
	process_image("nature.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for nature.bmp: ", end);

	off_all_leds();

	START_CYCLE_COUNT(start);
	process_image("cat.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for cat.bmp: ", end);

	off_all_leds();

	START_CYCLE_COUNT(start);
	process_image("nature2.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for nature2.bmp: ", end);

	off_all_leds();

	START_CYCLE_COUNT(start);
	process_image("cat2.bmp");
	STOP_CYCLE_COUNT(end, start);
	PRINT_CYCLES("Cycle count for cat2.bmp: ", end);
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

	turn_led_on(7);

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

    turn_led_on(8);

	bitstream_destroy(encoded);
}

void init_leds(void) {
	SRU2(HIGH, DPI_PBEN06_I);

	SRU2(HIGH, DPI_PBEN13_I);

	SRU2(HIGH, DPI_PBEN14_I);

	off_all_leds();
}

void turn_led_on(int num) {
	switch(num) {
		case 1:
			SRU2(HIGH, DPI_PB06_I);
			break;
		case 2:
			SRU2(HIGH, DPI_PB13_I);
			break;
		case 3:
			SRU2(HIGH, DPI_PB14_I);
			break;
		case 4:
			SRU(LOW, DAI_PBEN03_I);
			break;
		case 5:
			SRU(LOW, DAI_PBEN04_I);
			break;
		case 6:
			SRU(LOW, DAI_PBEN15_I);
			break;
		case 7:
			SRU(LOW, DAI_PBEN16_I);
			break;
		case 8:
			SRU(LOW, DAI_PBEN17_I);
			break;
		default:
			printf("LED number out of bounds");
			break;
	}
}
void turn_led_off(int num) {
	switch(num) {
		case 1:
			SRU2(LOW, DPI_PB06_I);
			break;
		case 2:
			SRU2(LOW, DPI_PB13_I);
			break;
		case 3:
			SRU2(LOW, DPI_PB14_I);
			break;
		case 4:
			SRU(HIGH, DAI_PBEN03_I);
			break;
		case 5:
			SRU(HIGH, DAI_PBEN04_I);
			break;
		case 6:
			SRU(HIGH, DAI_PBEN15_I);
			break;
		case 7:
			SRU(HIGH, DAI_PBEN16_I);
			break;
		case 8:
			SRU(HIGH, DAI_PBEN17_I);
			break;
		default:
			printf("LED number out of bounds");
			break;
	}
}
void on_all_leds(void) {
	SRU2(HIGH, DPI_PB06_I);
	SRU2(HIGH, DPI_PB13_I);
	SRU2(HIGH, DPI_PB14_I);
	SRU(LOW, DAI_PBEN03_I);
	SRU(LOW, DAI_PBEN04_I);
	SRU(LOW, DAI_PBEN15_I);
	SRU(LOW, DAI_PBEN16_I);
	SRU(LOW, DAI_PBEN17_I);
}
void off_all_leds(void) {
	SRU2(LOW, DPI_PB06_I);
	SRU2(LOW, DPI_PB13_I);
	SRU2(LOW, DPI_PB14_I);
	SRU(HIGH, DAI_PBEN03_I);
	SRU(HIGH, DAI_PBEN04_I);
	SRU(HIGH, DAI_PBEN15_I);
	SRU(HIGH, DAI_PBEN16_I);
	SRU(HIGH, DAI_PBEN17_I);
}
