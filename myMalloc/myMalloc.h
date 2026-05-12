//
// My malloc
//

#pragma once

#define MEMORY_SIZE 32768
extern unsigned char malloc_memory[MEMORY_SIZE];
static int mem_init = 0;

void *my_malloc(int size);
void my_free(void *ptr);

void set_allocation_data(unsigned char *memory_slot, int value, int taken);
int get_allocation_data(unsigned char *memory_slot);


//debug and testing functions
void randomize_memory();