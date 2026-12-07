/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   maze.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef MAZE_H
# define MAZE_H

# include <stdlib.h>
# include <time.h>
# include <stdio.h>
# include <fcntl.h>
# include <stdbool.h>

# define EMPTY ' '
# define WALL '#'
# define F_TWO '4'
# define BLUE 'B'
# define RED 'R'

# define NORTH 0
# define SOUTH 1
# define WEST 2
# define EAST 3

# define C_WALL "\033[47m  \033[0m"
# define C_EMPTY "  "
# define C_FTWO "\033[48;5;208m  \033[0m"
# define C_BLUE "\033[44m  \033[0m"
# define C_RED "\033[41m  \033[0m"

# define MAX_ROOMS 96
# define DUNGEON_THEMES 9

typedef struct s_room
{
	int	x;
	int	y;
	int	w;
	int	h;
	int	cx;
	int	cy;
	int	theme;
	int	hidden;
	int	shape;
}	t_room;

typedef struct s_maze
{
	char			**grid;
	int				**texmap;
	int				width;
	int				height;
	float			entry_x;
	float			entry_y;
	float			exit_x;
	float			exit_y;
	bool			is_perfect;
	unsigned int	seed;
	int				has_seed;
	int				room_textures;
	int				complexity;
	int				room_count;
	int				hidden_rooms;
	int				room_total;
	t_room			rooms[MAX_ROOMS];
}	t_maze;

typedef struct s_dungeon
{
	t_maze	*map;
	t_room	rooms[MAX_ROOMS];
	int		count;
	int		target;
	int		hidden_target;
	int		corridor_width;
}	t_dungeon;

int		maze_generator(t_maze *map);
int		dungeon_generate(t_maze *map);
void	dungeon_auto_size(t_maze *map);
void	dungeon_place_rooms(t_dungeon *d);
void	dungeon_apply_themes(t_dungeon *d);
void	dungeon_store_rooms(t_dungeon *d);
void	dungeon_connect(t_dungeon *d);
void	dungeon_place_exit(t_dungeon *d);
char	**alloc_grid(int width, int height);
int		**alloc_texmap(int width, int height);
void	free_grid(char **grid, int height);
void	free_texmap(int **texmap, int height);
void	print_cell(char c);
void	print_maze(t_maze *m);
void	shuffle_dirs(int *dirs);
void	init_dirs(int *dirs);
void	set_42_blocks(t_maze *m, int wc, int hc);
void	set_42_empty(t_maze *m, int wc, int hc);
void	put_ft_in_maze(t_maze *m);
void	get_step(int dir, int *dx, int *dy);
int		check_valid(t_maze *m, int nx, int ny, int dir);
void	visit(t_maze *m, int x, int y);
int		count_walls(t_maze *m, int x, int y, int *walls);
void	break_wall(t_maze *m, int x, int y, int dir);
void	process_cell(t_maze *m, int x, int y);
void	make_imperfect(t_maze *m);
void	init_grid(t_maze *m);
void	do_basic(t_maze *m);

#endif
