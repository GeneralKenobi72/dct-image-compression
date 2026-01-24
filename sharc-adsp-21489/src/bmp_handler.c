#include "bmp_handler.h"
#include <cycle_count.h>
#include <cycles.h>

void init_byte_stream(byte_stream *bs, FILE *f) {
    bs->f = f;
    bs->current_word = 0;
    bs->bytes_left_in_word = 0; // Force a read on first call
    bs->file_ended = 0;
}

int get_next_byte(byte_stream *bs) {
    if (bs->file_ended) return EOF;

    // If we used up the current word, read the next one
    if (bs->bytes_left_in_word == 0) {
        size_t read_count = fread(&bs->current_word, sizeof(uint32_t), 1, bs->f);
        if (read_count == 0) {
            bs->file_ended = 1;
            return EOF;
        }
        bs->bytes_left_in_word = 4;
    }

    // Extract the lowest byte (Little Endian unpacking)
    uint8_t byte = (bs->current_word) & 0xFF;

    // Shift the word down to get the next byte ready for next time
    bs->current_word >>= 8;
    bs->bytes_left_in_word--;

    return (int)byte;
}

void load_bmp_to_grayscale(const char* filename, int* width, int* height, uint8_t* grayscale) {

	cycle_t start, end;
	START_CYCLE_COUNT(start);

    FILE *fptr = fopen(filename, "rb");
    if(fptr == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return;
    }

    byte_stream bs;
    init_byte_stream(&bs, fptr);

    // Header reading
    uint8_t header[54];
    for(int i=0; i<54; i++) {
        int b = get_next_byte(&bs);
        if(b == EOF) {
        	printf("Error: EOF in header\n");
        	fclose(fptr);
        	return;
        }
        header[i] = (uint8_t)b;
    }

    // Check Signature 'BM'
    if (header[0] != 0x42 || header[1] != 0x4D) {
        printf("Error: Not a BMP file\n");
        fclose(fptr);
        return;
    }

    // Extract Offset (Bytes 10-13)
    uint32_t offset = header[10] | (header[11] << 8) | (header[12] << 16) | (header[13] << 24);

    // Extract Width (18-21) and Height (22-25)
    uint32_t w = header[18] | (header[19] << 8) | (header[20] << 16) | (header[21] << 24);
    uint32_t h = header[22] | (header[23] << 8) | (header[24] << 16) | (header[25] << 24);

    *width = (int)w;
    *height = (int)h;

    // Skip to pixel data
    for (int i = 54; i < offset; i++) {
        get_next_byte(&bs);
    }

    uint32_t total_pixels = w * h;

    // Pixels reading
    uint32_t row_padding = (4 - ((w * 3) % 4)) % 4;

    turn_led_on(1);

    int h4 = h/4;

    for(uint32_t y = 0; y < h; y++) {
        for(uint32_t x = 0; x < w; x++) {
            int b = get_next_byte(&bs);
            int g = get_next_byte(&bs);
            int r = get_next_byte(&bs);

            if (r == EOF) {
                printf("Error: Unexpected EOF at x:%d y:%d\n", x, y);
                free(grayscale);
                fclose(fptr);
                return;
            }

            int flipped_y = h - 1 - y;
            int index = flipped_y * w + x;

            // grayscale conversion
            float gray = 0.299f * r + 0.587f * g + 0.114f * b;
            grayscale[index] = (uint8_t)gray;
        }

        // Skip padding bytes
        for(uint32_t k = 0; k < row_padding; k++) {
            get_next_byte(&bs);
        }
        if(expected_false(y == h4))
        	turn_led_on(2);
        else if(expected_false(y == 2*h4))
            turn_led_on(3);
        else if(expected_false(y == 3*h4))
            turn_led_on(4);
    }
    turn_led_on(5);

    fclose(fptr);
    //printf("Image loaded successfully: %dx%d\n", w, h);

    STOP_CYCLE_COUNT(end, start);
    PRINT_CYCLES("\nUcitavanje fajla: ", end);
}
