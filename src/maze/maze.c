#include "maze.h"

void    free_grid(char **grid, int height)
{
    int i;

    if (!grid)
        return ;
    i = 0;
    while (i < height)
    {
        if (grid[i])
            free(grid[i]);
        i++;
    }
    free(grid);
}

char    **alloc_grid(int width, int height)
{
    char    **grid;
    int     i;

    grid = malloc(sizeof(char *) * height);
    if (!grid)
        return (NULL);
    i = 0;
    while (i < height)
    {
        grid[i] = malloc(sizeof(char) * width);
        if (!grid[i])
        {
            free_grid(grid, i);
            return (NULL);
        }
        i++;
    }
    return (grid);
}

int     maze_generator(t_maze *map)
{
    if (map->width % 2 == 0)
        map->width += 1;
    if (map->height % 2 == 0)
        map->height += 1;

    map->grid = alloc_grid(map->width, map->height);
    if (!map->grid)
        return (0);

    do_basic(map);
    return (1);
}
