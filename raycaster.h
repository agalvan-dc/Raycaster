#ifndef RAYCASTER_H
# define RAYCASTER_H

# define MINIMAP_SCALE 10
# define WIDTH 1600	
# define HEIGHT 1200

# include <SDL2/SDL.h>
# include <unistd.h> 
# include <stdbool.h>
# include <stdlib.h>
# include <fcntl.h>
# include <math.h>
# include "src/libft/libft.h"
# include "src/maze/maze.h"

typedef struct s_player
{
    double	pos_x;
    double	pos_y;
    double	dir_x;
    double	dir_y;
    double	x_plane;
    double	y_plane;
}	t_player;

typedef struct	s_engine
{
    SDL_Window		*pwindow;
    SDL_Renderer	*prenderer;
    SDL_Texture		*frame_buffer;
    SDL_Texture		*screen_texture;
    Uint32		pixel_buffer[WIDTH * HEIGHT];
    SDL_Surface		*psurface;
    t_player		player;
    t_maze		*map;
}	t_engine;

typedef struct	s_ray
{
    double	cam_x;
    double	ray_dir_x;
    double	ray_dir_y;
    int		map_x;
    int		map_y;
    double	side_dist_x;
    double	side_dist_y;
    double	delta_dist_x;
    double	delta_dist_y;
    int		step_x;
    int		step_y;
    int		hit;
    int		side;
    double	perp_wall_dist;
    int		line_height;
    int		draw_start;
    int		draw_end;
}	t_ray;

	    //Parsing.c
int	ft_parse_map(t_maze  *map, int fd);
int	ft_assign_map_value(t_maze *map, char *str);
void	ft_init_map_struct(t_maze *map);
int	ft_map_config(t_maze *map);

	    //player.c
void	ft_init_player(t_player *player, t_maze maze);
void	ft_validate_exit(t_maze *maze);


	    //engine.c
void	ft_init_ray(t_ray *ray, t_player *player, int x);
int	ft_init_engine(t_engine *engine);
void	ft_render_frame(t_engine *engine);
void	ft_calculate_line(t_ray *ray);
void	ft_perform_dda(t_ray *ray, t_maze *map);

	    //events
void	ft_game_loop(t_engine *engine);
bool	ft_handle_events(t_engine *engine);
bool	ft_update_player(t_engine *engine);
void	ft_render_floor_ceiling(t_engine *engine);

void	ft_render_minimap(t_engine *engine);

#endif
