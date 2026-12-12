#include "../../bin/all.h"
#include <stdio.h>
#include <stdint.h>
#include <assert.h>
#define RABIN_POLY UINT64_C(0x3DA3358B4DC173)
#define RABIN_WINDOW_SIZE 48
#define RABIN_TEST_DATA_SIZE 64


static uint64_t remainders_table[256];


uint64_t poly_division_remainder(uint64_t a){
  if(a == 0){
    return  0;
  }
  uint64_t ours = RABIN_POLY;
  for (int i = 0; i < 64;i ++){
    int max_bits  = 64 -  __builtin_clzll(a);
    //printf("max bits = %d\n", max_bits);
    if( max_bits >=  54){
      a ^= ours << (max_bits - 54);
      //printf("xor a = %lu\n", a);
      if(a == 0){
	return 0;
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
  return a;
}




uint64_t  big_polinom_division(unsigned _BitInt(386) a){

  if(a == 0){
    return  0;
  }
  uint64_t ours = RABIN_POLY;
  unsigned _BitInt(386) divisor = 0;
  divisor = divisor | (unsigned _BitInt(386)) ours;
  for (int i = 0; i < 386;i ++){
    int max_bits  = 386 -  __builtin_clzg(a);
    //printf("max bits = %d\n", max_bits);
    if( max_bits >=  54){
      a ^= divisor << (max_bits - 54);
      //      printf("xor a = %lu\n", a);
      if(a == 0){
	return 0;
      }else if(386 - __builtin_clzg(a) <  54){
	//printf("the remainder %lu is less than our poly, quitting with false \n", a);
	break;
      }else{
	//printf("trying one more time\n");
      }
    }else {
      break;;
    }
  }
  assert(a >> 64 == 0);
  return a;
  }

void create_remainders_table(uint64_t* remainders_array){

    for (int i =0; i< 256;i++){
      remainders_array[i] = big_polinom_division((unsigned _BitInt(386)) i << 376);
    }
}

void init_remainders_table(){

  for (int i =0; i< 256;i++){
    remainders_table[i] = big_polinom_division((unsigned _BitInt(386)) i << 376);
  }
}
				     

uint64_t rabin_window_slide( const uint8_t* content, int content_length){
  //uint64_t ours = RABIN_POLY;
  unsigned _BitInt(386) initial_window_polynomial = 0;
  for(size_t i = 0; i < RABIN_WINDOW_SIZE; i++){
    initial_window_polynomial =
      (initial_window_polynomial << 8) | content[i];
  }
  uint64_t remainder = big_polinom_division(initial_window_polynomial);
  for (int i=0;i < content_length - RABIN_WINDOW_SIZE ; i++){
    uint8_t min_byte = content[i + RABIN_WINDOW_SIZE];
    uint8_t max_byte = content[i];
    uint64_t   max_byte_share = big_polinom_division((unsigned _BitInt(386)) max_byte << 376);
    remainder ^= max_byte_share;

    remainder = poly_division_remainder(remainder << 8 ^ min_byte); 
    
  }

  return remainder;
}






uint64_t rabin_window_slide_with_table( const uint8_t* content, int content_length, const uint64_t* remainders_table){
  //uint64_t ours = RABIN_POLY;
  unsigned _BitInt(386) initial_window_polynomial = 0;
  for(size_t i = 0; i < RABIN_WINDOW_SIZE; i++){
    initial_window_polynomial =
      (initial_window_polynomial << 8) | content[i];
  }
  uint64_t remainder = big_polinom_division(initial_window_polynomial);
  for (int i=0;i < content_length - RABIN_WINDOW_SIZE ; i++){
    uint8_t min_byte = content[i + RABIN_WINDOW_SIZE];
    uint8_t max_byte = content[i];
    //    uint64_t   max_byte_share = big_polinom_division((unsigned _BitInt(386)) max_byte << 376);
    uint64_t   max_byte_share = remainders_table[max_byte];
    remainder ^= max_byte_share;

    remainder = poly_division_remainder(remainder << 8 ^ min_byte); 
    
  }

  return remainder;
}


size_t rabin_chunk_size(const uint8_t* content, const size_t  size ){
  if(size <  48){
    return size;
  }
  uint64_t remainder = 0;
  unsigned _BitInt(386) initial_window_polynomial = 0;
  for(size_t i = 0; i < RABIN_WINDOW_SIZE; i++){
    initial_window_polynomial =
      (initial_window_polynomial << 8) | content[i];
  }
  remainder = big_polinom_division(initial_window_polynomial);
  
  for (size_t i=0;i < size - RABIN_WINDOW_SIZE ; i++){
    uint8_t min_byte = content[i + RABIN_WINDOW_SIZE];
    uint8_t max_byte = content[i];
    //    uint64_t   max_byte_share = big_polinom_division((unsigned _BitInt(386)) max_byte << 376);
    uint64_t   max_byte_share = remainders_table[max_byte];
    remainder ^= max_byte_share;
    remainder = poly_division_remainder(remainder << 8 ^ min_byte); 
    if(i + 49 >= MIN_CHUNK_SIZE && i + 49 < MAX_CHUNK_SIZE){
      if((remainder & ((1ULL << 19) - 1)) == 0){
	return (size_t) i + 49;
      }
    }else if(i + 49 >= MAX_CHUNK_SIZE){
      return MAX_CHUNK_SIZE;
    }

    
  }

  return size;
}

  
