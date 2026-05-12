//
// My malloc
//

#include <stdio.h>
#include <stdlib.h>

#include "myMalloc/myMalloc.h"
#include "myMalloc/myValgrind.h"

int main()
{
    randomize_memory();

    myValgrind_print_memory_blocks();

    int *tmp = my_malloc(10);

    myValgrind_print_memory_blocks();

    my_free(tmp);

    myValgrind_print_memory_blocks();

    return 0;
}
