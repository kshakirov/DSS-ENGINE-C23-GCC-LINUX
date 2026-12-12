#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#include "../../lib/chunking/rabin_cdc.h"
#define RABIN_POLY UINT64_C(0x3DA3358B4DC173)
#define RABIN_WINDOW_SIZE 48
#define RABIN_TEST_DATA_SIZE 64



bool poly_divides(uint64_t a){
  uint64_t ours = RABIN_POLY;
  for (int i = 0; i < 64;i ++){
    int max_bits  = 64 -  __builtin_clzll(a);
    //printf("max bits = %d\n", max_bits);
    if( max_bits >=  54){
      a ^= ours << (max_bits - 54);
      //printf("xor a = %lu\n", a);
      if(a == 0){
	return true;
      }else if(64 - __builtin_clzll(a) <  54){
	//printf("the remainder %lu is less than our poly, quitting with false \n", a);
	break;
      }else{
	//printf("trying one more time\n");
      }
    }else {
      break;;
    }
  }
  return false;
}












void test_rabin_window_slide_with_table(const uint8_t* content,
                                        int content_length,
                                        const uint64_t* remainders_table){
  unsigned _BitInt(386) window_polynomial = 0;
  for(size_t i = 0; i < RABIN_WINDOW_SIZE; i++){
    window_polynomial = (window_polynomial << 8) | content[i];
  }

  uint64_t rolling_remainder = big_polinom_division(window_polynomial);

  for(int i = 0; i < content_length - RABIN_WINDOW_SIZE; i++){
    uint8_t old_byte = content[i];
    uint8_t new_byte = content[i + RABIN_WINDOW_SIZE];

    rolling_remainder ^= remainders_table[old_byte];
    rolling_remainder =
      poly_division_remainder((rolling_remainder << 8) ^ new_byte);

    window_polynomial = 0;
    for(size_t j = 0; j < RABIN_WINDOW_SIZE; j++){
      window_polynomial =
        (window_polynomial << 8) | content[i + 1 + j];
    }

    uint64_t full_recalculation =
      big_polinom_division(window_polynomial);
    assert(rolling_remainder == full_recalculation);
  }
}


int main(void){
  printf("Working with Rabin\n");

  const uint8_t test_window[RABIN_WINDOW_SIZE] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F
  };

  const uint8_t test_data[RABIN_TEST_DATA_SIZE] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F,
    0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27,
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F,
    0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F
  };

  assert(sizeof(test_window) == RABIN_WINDOW_SIZE);
  assert(sizeof(test_data) == RABIN_TEST_DATA_SIZE);
  for(size_t i = 0; i < RABIN_WINDOW_SIZE; i++){
    assert(test_data[i] == test_window[i]);
  }
  assert(test_data[RABIN_TEST_DATA_SIZE - 1] == 0x3F);

  unsigned _BitInt(386) test_window_polynomial = 0;
  for(size_t i = 0; i < RABIN_WINDOW_SIZE; i++){
    test_window_polynomial =
      (test_window_polynomial << 8) | test_window[i];
  }

  assert((test_window_polynomial >> 384) == 0);
  assert((uint8_t)(test_window_polynomial >> 368) == test_window[1]);
  assert((uint8_t)test_window_polynomial == test_window[47]);

  uint64_t a = UINT64_C(0x7B466B169B82E6);
  uint64_t b = UINT64_C(0x7B466B169B82E7);
      
  assert(poly_divides(a));
  assert(!poly_divides(b));
  uint64_t remainder = 0;
  uint64_t temp = 0;
  for (int y = 0; y < 8; y++){
    temp |= (uint64_t)test_window[y] << ((7 - y) * 8);
  }
  remainder = poly_division_remainder(temp);

  for (int i = 8; i < RABIN_WINDOW_SIZE; i++){
    uint64_t next_remainder = remainder << 8;
    uint64_t current_byte = (uint64_t)test_window[i];
    next_remainder |= current_byte;
    remainder = poly_division_remainder(next_remainder);
  }

  uint64_t result = big_polinom_division(test_window_polynomial);
  printf("result is %lu\n", (uint64_t)result);
  assert(remainder == result);

  uint64_t window_result =  rabin_window_slide(test_data, RABIN_TEST_DATA_SIZE);
  printf("window result is %lu\n", (uint64_t) window_result);
  uint64_t remainders_array[256];
  create_remainders_table(remainders_array);
  for(int i =0; i< 256;i++){
    //printf("[%d]=%lu\n", i, remainders_array[i]);
  }

  uint64_t window_result_table =  rabin_window_slide_with_table(test_data, RABIN_TEST_DATA_SIZE, remainders_array);
  printf("window result is %lu\n", (uint64_t) window_result_table);
  assert(window_result == window_result_table);
  test_rabin_window_slide_with_table(test_data, RABIN_TEST_DATA_SIZE,
                                     remainders_array);

  init_remainders_table();
  const char* path = "test/rabin/cdc_mixed_fixture.bin";
  FILE* file = fopen(path, "rb");
  if(!file){
    perror(path) ;
    exit(1);
  };
  

  fseek(file, 0, SEEK_END);
  size_t size = ftell(file);
  rewind(file);
   uint8_t* read_test_data = malloc(size);
  if(!read_test_data){
    fclose(file);
    exit(1);
  }
  size_t read_bytes = fread(read_test_data, 1, size, file);
  if(ferror(file)){
    printf("error\n");
  }else if(read_bytes != size){
    printf("not all bytes are readd\n");
    exit(1);
  }
  size_t offset =0;
  size_t remaining = 0;
  while (offset <  size){
    remaining = size - offset;
    size_t r = rabin_chunk_size(&read_test_data[offset], remaining);
    printf("r is %lu, size is %lu read_bytes = %lu \n", r, size, read_bytes);
    if (r < size){
      
    }
    offset += r;
  }
  free(read_test_data);
  fclose(file);
}
