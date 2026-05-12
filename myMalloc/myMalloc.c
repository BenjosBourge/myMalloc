//
// My malloc
//

#include "myMalloc.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void set_allocation_data(unsigned char *memory_slot, int value, int taken)
{
    taken %= 2;
    value %= MEMORY_SIZE;
    unsigned char c1 = value / 256;
    unsigned char c2 = value % 256;
    c1 += taken*128;
    *memory_slot = c1;
    *(memory_slot + 1) = c2;
}

int get_allocation_data(unsigned char *memory_slot)
{
    unsigned char c1 = *memory_slot;
    unsigned char c2 = *memory_slot + 1;
    return c1 * 256 + c2;
}

void *my_malloc(int size)
{
    if (!mem_init) {
        mem_init = 1;
        set_allocation_data(malloc_memory, MEMORY_SIZE - 2, 0);
    }

    int index = 0;
    while (index < MEMORY_SIZE) {
        int value = get_allocation_data(malloc_memory + index);
        int taken = value & MEMORY_SIZE;
        value >>= 1;

        if (taken || size > value) {
            index += value + 2;
            continue;
        }

        set_allocation_data(malloc_memory + index, size, 1);
        set_allocation_data(malloc_memory + index + 2 + size, value - (size + 2), 0);

        return &(malloc_memory[index + 2]);
    }

    return NULL;
}

void my_free(void *ptr)
{
    unsigned char *memory_slot = (unsigned char *)ptr - 2;

    int value = get_allocation_data(memory_slot);
    value >>= 1;

    if (!(memory_slot == malloc_memory && value == MEMORY_SIZE - 2)) {
        int valueNext = get_allocation_data(memory_slot + value + 2);
        int taken = value & MEMORY_SIZE;
        valueNext >>= 1;

        if (!taken)
            value += valueNext;
    }

    set_allocation_data(memory_slot, value, 0);
}