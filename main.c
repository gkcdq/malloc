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

    printf("Test Realloc\n");

    t_block *blk_avant = (t_block *)map1 - 1;
    printf("Taille stockée AVANT realloc : %zu octets\n", blk_avant->size);

    map1 = my_realloc(map1, 80);
    
    t_block *blk_apres = (t_block *)map1 - 1;
    printf("Taille stockée APRÈS realloc  : %zu octets\n", blk_apres->size);

    my_free(map1);
    my_free(map2);

    // printf("Test Free\n");
    // while(1)
    // {
    //     void *ptr = my_malloc(100000);
    //     my_free(ptr);
    // }
    return 0;
}

// cc main.c -L. -lft_malloc -Wl,-rpath,. -Iinclude -o test_mallocy