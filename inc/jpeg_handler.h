#ifndef  JPEG_HANDLER_H
#define JPEG_HANDLER_H

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "main.h"
#include <string.h>
#include <math.h>

void write_jpeg(const char* filename, int16_t width, int16_t height, uint8_t* huffman_data, size_t huffman_size);

#endif
