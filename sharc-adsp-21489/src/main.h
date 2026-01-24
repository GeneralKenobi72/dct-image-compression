#ifndef MAIN_H
#define MAIN_H

#ifndef uint8_t
typedef unsigned char uint8_t;
#endif

#ifndef uint16_t
typedef unsigned short uint16_t;
#endif

#ifndef int8_t
typedef char int8_t;
#endif

#ifndef int16_t
typedef short int16_t;
#endif

#include "bmp_handler.h"
#include "jpeg_handler.h"
#include "jpeg_compression.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <cycle_count.h>
#include <cycles.h>
#include <builtins.h>
#include <sru.h>

void process_image(const char* filename);
void turn_led_on(int num);
void turn_led_off(int num);
void on_all_leds(void);
void off_all_leds(void);
void init_leds(void);

#endif
