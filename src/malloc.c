# include "../inc/malloc.h"

int main ()
{

    // malloc
    char *map = mmap(NULL, 1234, PROT_READ | PROT_WRITE, MAP_ANONYMOUS | MAP_PRIVATE, -1, 0);
    if (map == MAP_FAILED)
    {
        perror("Error mmap\n");
        return 1;
    }
    int i = 0;
    while(i < 9)
    {
        map[i] = 'a';
        i++;
    }
    map[i] = '\0';
    printf("%s\n", map);

    /////////////////////////////////////
}