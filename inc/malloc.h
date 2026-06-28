#ifndef MALLOC_H
# define MALLOC_H

#define TINY_MAX 128
#define SMALL_MAX 1024
#define ALIGN16(size) (((size) + 15) & ~15)

# include <unistd.h>
# include <string.h>
# include <stddef.h>
# include <sys/mman.h>
# include <sys/resource.h>
# include <stdio.h>
# include <pthread.h>
# include <stdlib.h>
# include "../libft/libft.h"

typedef struct s_block
{
    size_t size;
    int is_allocated;
    struct s_block *next;
    struct s_block *prev;
} t_block ; 

typedef struct s_env
{
    t_block *tiny_arena;
    t_block *small_arena;
} t_env;

extern t_env g_env;
extern pthread_mutex_t g_malloc_mutex;

void *my_malloc(size_t size);
void my_free(void *ptr);
void *my_realloc(void *ptr, size_t size);
size_t alignPage(size_t total_size);

#endif