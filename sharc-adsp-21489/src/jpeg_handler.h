#ifndef  JPEG_HANDLER_H
#define JPEG_HANDLER_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "main.h"
#include <string.h>
#include <math.h>

/* Byte writer Helper
 * This structure keeps track of the 32-bit words we write to the jpeg file
 */
typedef struct {
    FILE* fp;
    uint32_t buffer;
    int count;
} jpeg_writer;

void writer_putc(jpeg_writer* jw, uint8_t byte);

void writer_write_array(jpeg_writer* jw, const uint8_t* data, size_t size);

void writer_close(jpeg_writer* jw);

void write_jpeg(const char* filename, int16_t width, int16_t height, uint8_t* huffman_data, size_t huffman_size);

#endif
