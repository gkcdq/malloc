#include "../inc/malloc.h"

void my_free(void *ptr)
{
    if (ptr == NULL)
        return;
    pthread_mutex_lock(&g_malloc_mutex);

    t_block *blk = (t_block *)ptr - 1;

    blk->is_allocated = 0;

    if (blk->size > SMALL_MAX)
    {
        size_t size = alignPage(blk->size + sizeof(t_block));
        munmap(blk, size);
    }
    else
    {
        if (blk->next && blk->next->is_allocated == 0)
        {
            blk->size += sizeof(t_block) + blk->next->size;
            blk->next = blk->next->next;
            if (blk->next)
                blk->next->prev = blk;
        }
        if (blk->prev && blk->prev->is_allocated == 0)
        {
            blk->prev->size += sizeof(t_block) + blk->size;
            blk->prev->next = blk->next;
            if (blk->next)
                blk->next->prev = blk->prev;
        }
    }
    pthread_mutex_unlock(&g_malloc_mutex);
}