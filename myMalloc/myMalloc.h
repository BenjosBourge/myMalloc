//
// My malloc
//

#define MEMORY_SIZE 32768
static unsigned char malloc_memory[MEMORY_SIZE];
static int mem_init = 0;

void *my_malloc(int size);
void my_free(void *ptr);