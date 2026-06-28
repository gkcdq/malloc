#include "../inc/malloc.h"

void *my_realloc(void *ptr, size_t size)
{
    if (ptr == NULL)
        return my_malloc(size);
    if (size == 0)
    {
        my_free(ptr);
        return NULL;
    }
    t_block *blk = (t_block *)ptr - 1;
    size_t sizeBy16 = ALIGN16(size);
    if (sizeBy16 <= blk->size)
        return ptr;
    void *new_ptr = my_malloc(size);
    if (!new_ptr)
        return NULL;
    ft_memcpy(new_ptr, ptr, blk->size);
    my_free(ptr);
    return new_ptr;
}