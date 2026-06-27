# include "../inc/malloc.h"

t_env g_env = {NULL, NULL};
pthread_mutex_t g_malloc_mutex = PTHREAD_MUTEX_INITIALIZER;

size_t alignPage(size_t total_size)
{
    size_t page_size;

    page_size = (size_t)sysconf(_SC_PAGESIZE);
    if (total_size % page_size != 0)
    {
        total_size = ((total_size / page_size) + 1) * page_size;
    }
    return total_size;
}

static t_block *LookingFreeArena(size_t size)
{
    t_block *blk;
    if (size <= TINY_MAX)
    {
        blk = g_env.tiny_arena;
    }
    else
        blk = g_env.small_arena;
    while(blk)
    {
        if (blk->is_allocated == 0 && blk->size >= size)
            return blk;
        blk = blk->next;
    }
    return NULL;
}

static void *CreateNewArena(size_t size)
{
    size_t arena_size;

    if (size <= TINY_MAX)
        arena_size = 100 * (TINY_MAX + sizeof(t_block));
    else
        arena_size = 100 * (SMALL_MAX + sizeof(t_block));

    arena_size = alignPage(arena_size);

    void *memory = mmap(NULL, arena_size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    if (memory == MAP_FAILED)
    {
        return NULL;
    }
    t_block *first_block = (t_block *)memory;
    first_block->size = size; 
    first_block->is_allocated = 1;
   
    t_block *next_block = (t_block *)((char *)first_block + sizeof(t_block) + size);
    next_block->size = arena_size - (sizeof(t_block) * 2) - size;
    next_block->is_allocated = 0;
    next_block->next = NULL;
    next_block->prev = first_block;
    first_block->next = next_block;
    if (size <= TINY_MAX)
    {
        if (g_env.tiny_arena != NULL)
        {
            next_block->next = g_env.tiny_arena;
            g_env.tiny_arena->prev = next_block;
        }
        g_env.tiny_arena = first_block;
    }
    else
    {
        if (g_env.small_arena != NULL)
        {
            next_block->next = g_env.small_arena;
            g_env.small_arena->prev = next_block;
        }
        g_env.small_arena = first_block;
    }
    return (void *)(first_block + 1);
}

void *my_malloc(size_t size)
{
    void *allocate = NULL;
    pthread_mutex_lock(&g_malloc_mutex);
    size_t sizeBy16 = ALIGN16(size);
    if (sizeBy16 > SMALL_MAX)
    {
        size_t page_size = alignPage(sizeBy16 + sizeof(t_block));
        allocate = mmap(NULL, page_size, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
        if (allocate == MAP_FAILED)
        {
            pthread_mutex_unlock(&g_malloc_mutex);
            return NULL;
        }
        t_block *header = (t_block *)allocate;
        header->size = sizeBy16;      
        header->is_allocated = 1;      
        header->next = NULL;           
        header->prev = NULL;          
        allocate = header + 1;
    }
    else
    {
        t_block *found_blk = LookingFreeArena(sizeBy16);
        if (found_blk != NULL)
        {
            if (found_blk->size >= sizeBy16 + sizeof(t_block) + 16)
            {
                t_block *next_free = (t_block *)((char *)found_blk + sizeof(t_block) + sizeBy16);
                
                next_free->size = found_blk->size - sizeof(t_block) - sizeBy16;
                next_free->is_allocated = 0;
                
                next_free->next = found_blk->next;
                next_free->prev = found_blk;
                if (found_blk->next)
                    found_blk->next->prev = next_free;
                
                found_blk->next = next_free;
                found_blk->size = sizeBy16;
            }
            found_blk->is_allocated = 1;
            allocate = found_blk + 1;
        }
        else
        {
            allocate = CreateNewArena(sizeBy16);
        }
    }
    pthread_mutex_unlock(&g_malloc_mutex);
    return allocate;
}