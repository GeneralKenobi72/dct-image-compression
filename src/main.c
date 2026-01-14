#include "../inc/main.h"

int main(int argc, char* argv[]) {
	int width, height;
	uint8_t* greyscale = load_bmp_to_grayscale("data/greyscale_test.bmp", &width, &height);

	printf("width: %d\nHeight: %d\n", width, height);

	for (int x = 0; x < width*height ; x++) {
		if(x%width==0)
			printf("\n");
        printf("(0x%02X) ", greyscale[x]);
    }
	
	free(greyscale);
	return 0;
}
