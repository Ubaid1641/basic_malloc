#include "allocator.h"
#include <stdio.h>

int main() {
    printf("Testing my_malloc and my_free...\n");
    
    int* arr = (int*)my_malloc(10 * sizeof(int));
    if (arr == NULL) {
        printf("Allocation failed!\n");
        return 1;
    }
    
    for (int i = 0; i < 10; i++) {
        arr[i] = i * 10;
    }
    
    for (int i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    
    my_free(arr);
    printf("Free successful!\n");
    
    return 0;
}