//
// My malloc
//

#include "myValgrind.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void myValgrind_print_memory_blocks()
{
    if (!mem_init) {
        mem_init = 1;
        set_allocation_data(malloc_memory, MEMORY_SIZE - 2, 0);
    }

    printf("Valgrind mapping of memory:\n");

    int index = 0;
    while (index < MEMORY_SIZE) {
        int value = get_allocation_data(malloc_memory + index);
        int taken = value & MEMORY_SIZE;
        value = value & MEMORY_SIZE - 1;

        if (taken)
            printf("Allocated memory block at index %d of size %d\n", index + 2, value);
        else
            printf("Free memory block at index %d of size %d\n", index + 2, value);

        index += value + 2;
    }

    printf("\n");
}