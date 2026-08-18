#include "allocator.h"
#include <unistd.h>

static block_meta* free_list_head = NULL;

static block_meta* get_meta_ptr(void* ptr) {
    return (block_meta*)((char*)ptr - sizeof(block_meta));
}

static block_meta* request_memory(size_t size) {
    size_t total_size = sizeof(block_meta) + size;
    block_meta* block = sbrk(total_size);
    
    if (block == (void*)-1) {  // sbrk failure
        return NULL;
    }
    
    block->size = size;
    block->is_free = 0;
    block->next = NULL;
    
    return block;
}

static block_meta* find_free_block(size_t size) {
    block_meta* current = free_list_head;
    
    while (current != NULL) {
        if (current->is_free == 1 && current->size >= size) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

static void split_block(block_meta* block, size_t size) {
    size_t remaining = block->size - size;
    
    
    if (remaining > sizeof(block_meta)) {
        
        block_meta* new_block = (block_meta*)((char*)block + sizeof(block_meta) + size);
        
        new_block->size = remaining - sizeof(block_meta);
        new_block->is_free = 1;
        new_block->next = block->next;
        
        block->size = size;
        block->next = new_block;
    }
}

void* my_malloc(size_t size) {
    if (size <= 0) {
        return NULL;
    }
    
    block_meta* block = find_free_block(size);
    
    if (block == NULL) {
        
        block = request_memory(size);
        if (block == NULL) {
            return NULL;  
        }
        
       
        block->next = free_list_head;
        free_list_head = block;
    }
    
    
    split_block(block, size);
    
    
    block->is_free = 0;
    
    
    return (char*)block + sizeof(block_meta);
}

void my_free(void* ptr) {
    if (ptr == NULL) {
        return;
    }
    
    
    block_meta* block = get_meta_ptr(ptr);
    
    
    block->is_free = 1;
    
    
}