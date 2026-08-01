#include "../../raycaster.h"


void	ft_init_player(t_player *player, t_maze maze)
{
    player->pos_x = maze.entry_x;
    player->pos_y = maze.entry_y;

    player->dir_x = 1.0;
    player->dir_y = 0.0;

    player->x_plane = 0.0;
    player->y_plane = 0.66;
}
