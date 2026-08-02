#include "../../raycaster.h"

void ft_validate_exit(t_maze *maze)
{
    int grid_x = maze->exit_x + (maze->width / 2);
    int grid_y = (maze->height / 2) - maze->exit_y;

    if (grid_x >= 1 && grid_x < maze->width - 1 && 
        grid_y >= 1 && grid_y < maze->height - 1 && 
        maze->grid[grid_y][grid_x] != WALL)
    {
        maze->grid[grid_y][grid_x] = 'E';
        return ;
    }

    while (1)
    {
        int rx = (rand() % (maze->width - 2)) + 1;
        int ry = (rand() % (maze->height - 2)) + 1;

        if (maze->grid[ry][rx] != WALL)
        {
            maze->grid[ry][rx] = 'E';
            maze->exit_x = rx - (maze->width / 2);
            maze->exit_y = (maze->height / 2) - ry;
            return ;
        }
    }
} 

void	ft_init_player(t_player *player, t_maze maze)
{
    int grid_x = maze.entry_x + (maze.width / 2);
    int grid_y = (maze.height / 2) - maze.entry_y;

    if (grid_x >= 0 && grid_x < maze.width && 
        grid_y >= 0 && grid_y < maze.height && 
        maze.grid[grid_y][grid_x] != WALL)
    {
           player->pos_x = (float)grid_x + 0.5f;
        player->pos_y = (float)grid_y + 0.5f;
    }
    else
    {
        player->pos_x = (maze.width / 2.0f) + 0.5f;
        player->pos_y = (maze.height / 2.0f) + 0.5f;
    }

    player->dir_x = 0.0f;
    player->dir_y = -1.0f;
    player->x_plane = 0.66f;
    player->y_plane = 0.0f;
}
