#include "../inc/bmp_handler.h"

uint8_t* load_bmp_to_grayscale(const char* filename, int* width, int* height) {
	bmp_header header;
	bmp_dib_header dib;
	FILE *fptr = fopen(filename, "rb");

	if(fptr == NULL) {
		printf("Error: Cannot open file\n");
		return NULL;
	}

	if(fread(&header, sizeof(bmp_header), 1, fptr) != 1) {
		printf("Error reading file\n");
		fclose(fptr);
		return NULL;
	}

	if (fread(&dib, sizeof(bmp_dib_header), 1, fptr) != 1) {
         printf("Error: Cannot read DIB header.\n");
         fclose(fptr);
         return NULL;
    }

	if (header.type != 0x4D42) { // 'BM'
        printf("Error: File is not a BMP.\n");
        fclose(fptr);
        return NULL;
    }

	fseek(fptr, header.offset, SEEK_SET);
	
	uint32_t data_size = dib.image_width * dib.image_height * 3;
	
	uint32_t row_padding = (4 - ((dib.image_width * 3) % 4)) % 4;
	uint32_t width_padd = (dib.image_width * 3) + row_padding; // width of row with padding included
	int is_bttm_up = (dib.image_height > 0);

	uint8_t* data = (uint8_t*)malloc(data_size);
	if(data == NULL) {
		printf("Error: Could not allocate memory for image data\n");
		fclose(fptr);
		return NULL;
	}

	uint8_t* grayscale = (uint8_t*)malloc(data_size);
	if(grayscale == NULL) {
		printf("Error: Could not allocate memory for grayscale\n");
		fclose(fptr);
		return NULL;
	}

	for(int y=0;y<dib.image_height;y++) {
		int actual_y = is_bttm_up ? (dib.image_height - 1 - y) : y;
		for(int x=0;x<dib.image_width;x++) {
			uint8_t b, g, r;
			fread(&b, 1, 1, fptr);
            fread(&g, 1, 1, fptr);
            fread(&r, 1, 1, fptr);

			int index = y*dib.image_width + x;
			data[index * 3 + 0] = r;
            data[index * 3 + 1] = g;
            data[index * 3 + 2] = b;

			grayscale[index] = (uint8_t)(0.299f * r + 0.587f * g + 0.114f * b);
		}
		for(int i=0; i<row_padding;i++) {
			uint8_t temp;
			fread(&temp, 1, 1, fptr);
		}

	}
	*width = dib.image_width;
	*height = dib.image_height;
	fclose(fptr);
	free(data);

	return grayscale;
}

void store_image(const char* filename, uint8_t* img_data) {

}
