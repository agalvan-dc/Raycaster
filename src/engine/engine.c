#include "../../raycaster.h"

int	ft_init_engine(t_engine *engine)
{
    SDL_Surface	*tmp_surface;

    if (SDL_Init(SDL_INIT_VIDEO) < 0)
	return (write(2, "Error initializing SDL...\n", 26), 0);
    engine->pwindow = SDL_CreateWindow("Raycaster - agalvan-",
	    SDL_WINDOWPOS_CENTERED,
	    SDL_WINDOWPOS_CENTERED,
	    WIDTH, HEIGHT, SDL_WINDOW_SHOWN);

    if (!engine->pwindow)
	return (SDL_Quit(), write(2, "Error creating window\n", 22), 0);
    engine->prenderer = SDL_CreateRenderer(engine->pwindow, -1,
	    SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);

    if (!engine->prenderer)
	return (SDL_Quit(), write(2, "Error creating renderer\n", 24), 0);
    
    engine->screen_texture = SDL_CreateTexture(engine->prenderer,
	    SDL_PIXELFORMAT_RGBA8888,
	    SDL_TEXTUREACCESS_STREAMING,
	    WIDTH, HEIGHT);
    SDL_SetRelativeMouseMode(SDL_TRUE);
    tmp_surface = SDL_LoadBMP("src/engine/stone.bmp");
    if (!tmp_surface)
	return (write(2, "Error in .bmp\n", 14),0);

    engine->psurface = SDL_ConvertSurfaceFormat(tmp_surface,
	    SDL_PIXELFORMAT_RGBA8888, 0);
    SDL_FreeSurface(tmp_surface);
    if (!engine->psurface)
	return (write(2, "Error in converting BMP\n", 24), 0);
    return (1);
}

void	ft_init_ray(t_ray *ray, t_player *player, int x)
{
    ray->cam_x = 2.0 * x / (double)WIDTH - 1.0;
    ray->ray_dir_x = player->dir_x + player->x_plane * ray->cam_x;
    ray->ray_dir_y = player->dir_y + player->y_plane * ray->cam_x;
    
    ray->map_x = (int)player->pos_x;
    ray->map_y = (int)player->pos_y;

    ray->delta_dist_x = (ray->ray_dir_x == 0) ? 1e30 : fabs(1.0 / ray->ray_dir_x);
    ray->delta_dist_y = (ray->ray_dir_y == 0) ? 1e30 : fabs(1.0 / ray->ray_dir_y);

    ray->hit = 0;

    if (ray->ray_dir_x < 0)
    {
	ray->step_x = -1;
	ray->side_dist_x = (player->pos_x - ray->map_x) * ray->delta_dist_x;
    }
    else
    {
	ray->step_x = 1;
	ray->side_dist_x = (ray->map_x + 1.0 - player->pos_x) * ray->delta_dist_x;
    }
    if (ray->ray_dir_y < 0)
    {
	ray->step_y = -1;
	ray->side_dist_y = (player->pos_y - ray->map_y) * ray->delta_dist_y;
    }
    else
    {
	ray->step_y = 1;
	ray->side_dist_y = (ray->map_y + 1.0 - player->pos_y) * ray->delta_dist_y;
    }
}

void ft_perform_dda(t_ray *ray, t_maze *map)
{
    if (!ray || !map || !map->grid)
        return ;

    while (ray->hit == 0)
    {
        if (ray->side_dist_x < ray->side_dist_y)
        {
            ray->side_dist_x += ray->delta_dist_x;
            ray->map_x += ray->step_x;
            ray->side = 0;
        }
        else
        {
            ray->side_dist_y += ray->delta_dist_y;
            ray->map_y += ray->step_y;
            ray->side = 1;
        }
        if (ray->map_x < 0 || ray->map_x >= map->width ||
            ray->map_y < 0 || ray->map_y >= map->height)
        {
            ray->hit = 1;
            break ;
        }
        if (map->grid[ray->map_y][ray->map_x] == WALL)
            ray->hit = 1;
    }
}

void	ft_calculate_line(t_ray *ray)
{
    if (ray->side == 0)
	ray->perp_wall_dist = (ray->side_dist_x - ray->delta_dist_x);
    else
	ray->perp_wall_dist = (ray->side_dist_y - ray->delta_dist_y);

    ray->line_height = (int)(HEIGHT / ray->perp_wall_dist);

    ray->draw_start = -ray->line_height / 2 + HEIGHT / 2;
    if (ray->draw_start < 0)
	ray->draw_start = 0;

    ray->draw_end = ray->line_height / 2 + HEIGHT / 2;
    if (ray->draw_end >= HEIGHT)
	ray->draw_end = HEIGHT - 1;
}

void	ft_render_frame(t_engine *engine)
{
    int		x;
    int		y;
    t_ray	ray;
    Uint32	wall_color;
    
    SDL_SetRenderDrawColor(engine->prenderer, 0, 0, 0, 255);
    SDL_RenderClear(engine->prenderer);

    ft_render_floor_ceiling(engine);
    x = 0;
    while (x < WIDTH)
    {
	ft_init_ray(&ray, &engine->player, x);
	ft_perform_dda(&ray, engine->map);
	ft_calculate_line(&ray);

	if (ray.side == 1)
	    wall_color = 0x555555FF;
	else
	    wall_color = 0x3A3A3AFF;
	y = ray.draw_start;
	while (y <= ray.draw_end)
	{
	    if (y >= 0 && y < HEIGHT)
		engine->pixel_buffer[y * WIDTH + x] = wall_color;
	    y++;
	}
	x++;
    }
    SDL_UpdateTexture(engine->screen_texture, NULL, engine->pixel_buffer, WIDTH * sizeof(Uint32));
    SDL_RenderCopy(engine->prenderer, engine->screen_texture, NULL, NULL);
}
