#include "inc/malloc.h"

#include "inc/malloc.h"
#include <stdio.h>
#include <string.h>

int main()
{
    printf("--- Test des adresses ---\n");
    char *map1 = my_malloc(10);
    char *map2 = my_malloc(10);

    printf("Pointeur map1 : %p\n", (void*)map1);
    printf("Pointeur map2 : %p\n", (void*)map2);

    my_free(map1);
    my_free(map2);

    // while(1)
    // {
    //     void *ptr = my_malloc(100000);
    //     my_free(ptr);
    // }
    return 0;
}

// cc main.c -L. -lft_malloc -Wl,-rpath,. -Iinclude -o test_malloc