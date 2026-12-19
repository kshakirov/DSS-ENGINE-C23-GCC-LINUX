#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "../lib/storage/storage.h"

#define TASK_QUEUE_CAPACITY 100
#define MIN_CHUNK_SIZE ((size_t)128 * 1024)
#define AVG_CHUNK_SIZE ((size_t)512 * 1024)
#define MAX_CHUNK_SIZE ((size_t)2 * 1024 * 1024)


typedef  enum{
  CMD_PUT,
  CMD_GET
}CMD_TYPE;

typedef struct CmdData {
  int id;
  const uint8_t* content;
  const char* filename;
  size_t content_size;
  CMD_TYPE type;
  unsigned char* result;
  size_t result_size;
  
}
CmdData;


typedef struct  {
  int id;
  void* rsp;          // Сюда сохраним расчетный указатель стека
  void* stack_bottom; // Храним для будущего munmap
  void (*entry) (CmdData*);
  CmdData* data;
 
 
}Coroutine;

typedef struct {
  int id;
} TaskContext;

typedef enum{
  TASK_CREATED,
  TASK_READY,
  TASK_COMPLETED,
  TASK_RUNNING,
  TASK_FAILED
}TASK_STATUS;
  



typedef struct {
  int id;
  TaskContext* context;
  TASK_STATUS status;
  CmdData* cmdData;
  size_t bytes_processed;
  HashIndex* block_indices;
  size_t block_count;
  size_t block_capacity;
  size_t source_block_count;
  size_t current_block;
  const HashIndex* source_block_indices;
  
}Task;

typedef struct {
  int id;
  Task* task_queue[TASK_QUEUE_CAPACITY];
  size_t task_count;
  size_t current_task;
  
}Dispatcher;

