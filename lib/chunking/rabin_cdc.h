#pragma once
#include <stdint.h>
#include <stdlib.h>


void create_remainders_table(uint64_t* remainders_array);
uint64_t poly_division_remainder(uint64_t a);
uint64_t big_polinom_division(unsigned _BitInt(386) a);
uint64_t rabin_window_slide( const uint8_t* content, int content_length);

uint64_t rabin_window_slide_with_table( const uint8_t* content, int content_length, const uint64_t* remainders_table);
size_t rabin_chunk_size(const uint8_t* content, const size_t size );
void init_remainders_table();
