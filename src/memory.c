#include <stdlib.h>
#include "memory.h"

void *memory_allocate(size_t size){
    if(size == 0){
        return NULL;
    }

    return malloc(size);
}

void memory_release(void *ptr){
    free(ptr);
}
