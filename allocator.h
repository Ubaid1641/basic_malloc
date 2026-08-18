#ifndef ALLOCATOR_H
#define ALLOCATOR_H

#include <stddef.h>

typedef struct block_meta {
    size_t size;
    struct block_meta* next;
    int is_free;
} block_meta;

void* my_malloc(size_t size);
void my_free(void* ptr);

#endif