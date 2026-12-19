#pragma once
#include <stdint.h>
#include <stddef.h>

typedef int32_t HashIndex;
typedef struct  {
    size_t size;
    uint8_t content[];
}BlockAddress;

HashIndex process_file(const char*, const uint8_t*, size_t size);

const BlockAddress *get_block(HashIndex idx);

