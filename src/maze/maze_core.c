#include "maze.h"

void	init_grid(t_maze *m)
{
	int	x;
	int	y;

	y = 0;
	while (y < m->height)
	{
		x = 0;
		while (x < m->width)
		{
			m->grid[y][x] = WALL;
			x++;
		}
		y++;
	}
}

void	do_basic(t_maze *m)
{
    int array_entry_x;
    int array_entry_y;
    int array_exit_x;
    int array_exit_y;

    init_grid(m);
    put_ft_in_maze(m);
    visit(m, 1, 1);
    make_imperfect(m);

    array_entry_x = (int)m->entry_x + (m->width / 2);
    array_entry_y = (int)m->entry_y + (m->height / 2);
    array_exit_x = (int)m->exit_x + (m->width / 2);
    array_exit_y = (int)m->exit_y + (m->height / 2);

    m->grid[array_entry_y][array_entry_x] = BLUE;
    m->grid[array_exit_y][array_exit_x] = RED;
}
