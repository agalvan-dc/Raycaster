#include "../../raycaster.h"

static void ft_draw_circle(SDL_Renderer *renderer, int center_x, int center_y, int radius)
{
    int w;
    int h;
    int dx;
    int dy;

    w = 0;
    while (w < radius * 2)
    {
        h = 0;
        while (h < radius * 2)
        {
            dx = radius - w;
            dy = radius - h;
            if ((dx * dx + dy * dy) <= (radius * radius))
                SDL_RenderDrawPoint(renderer, center_x + dx, center_y + dy);
            h++;
        }
        w++;
    }
}

void    ft_render_minimap(t_engine *engine)
{
    int         y;
    int         x;
    SDL_Rect    tile;
    int         center_x;
    int         center_y;
    int         radius;
    int         line_length;

    if (!engine || !engine->map || !engine->map->grid)
        return ;

    tile.w = MINIMAP_SCALE;
    tile.h = MINIMAP_SCALE;
    y = 0;
    while (y < engine->map->height)
    {
        x = 0;
        while (x < engine->map->width)
        {
            if (engine->map->grid[y][x] == WALL)
            {
                tile.x = x * MINIMAP_SCALE;
                tile.y = y * MINIMAP_SCALE;
                SDL_SetRenderDrawColor(engine->prenderer, 200, 200, 200, 255);
                SDL_RenderFillRect(engine->prenderer, &tile);
            }
            else if (engine->map->grid[y][x] == 'E')
            {
                tile.w = MINIMAP_SCALE;
                tile.h = MINIMAP_SCALE;
                tile.x = x * MINIMAP_SCALE;
                tile.y = y * MINIMAP_SCALE;

		SDL_SetRenderDrawColor(engine->prenderer, 50, 205, 50, 255);
                SDL_RenderFillRect(engine->prenderer, &tile);
            }
            x++;
        }
        y++;
    }

    center_x = (int)(engine->player.pos_x * MINIMAP_SCALE);
    center_y = (int)(engine->player.pos_y * MINIMAP_SCALE);
    radius = MINIMAP_SCALE / 3;
    line_length = MINIMAP_SCALE;

    SDL_SetRenderDrawColor(engine->prenderer, 204, 119, 34, 255);
    ft_draw_circle(engine->prenderer, center_x, center_y, radius);

    SDL_SetRenderDrawColor(engine->prenderer, 255, 255, 255, 255);
    SDL_RenderDrawLine(engine->prenderer, 
                       center_x, 
                       center_y, 
                       center_x + (int)(engine->player.dir_x * line_length), 
                       center_y + (int)(engine->player.dir_y * line_length));
}

void ft_render_floor_ceiling(t_engine *engine)
{
    int     y;
    int     x;
    Uint32  *tex_pixels;

    if (!engine || !engine->prenderer || !engine->psurface || !engine->psurface->pixels)
        return ;

    tex_pixels = (Uint32 *)engine->psurface->pixels;

    y = (HEIGHT / 2) + 1;
    while (y < HEIGHT)
    {
        int p = y - (HEIGHT / 2);

        float ray_dir_x0 = engine->player.dir_x - engine->player.x_plane;
        float ray_dir_y0 = engine->player.dir_y - engine->player.y_plane;
        float ray_dir_x1 = engine->player.dir_x + engine->player.x_plane;
        float ray_dir_y1 = engine->player.dir_y + engine->player.y_plane;

        float pos_z = 0.5f * HEIGHT;
        float row_distance = pos_z / p;

        float floor_step_x = row_distance * (ray_dir_x1 - ray_dir_x0) / WIDTH;
        float floor_step_y = row_distance * (ray_dir_y1 - ray_dir_y0) / WIDTH;

        float floor_x = engine->player.pos_x + row_distance * ray_dir_x0;
        float floor_y = engine->player.pos_y + row_distance * ray_dir_y0;

        x = 0;
        while (x < WIDTH)
        {
            float fx = floor_x - floorf(floor_x);
            float fy = floor_y - floorf(floor_y);

            int tex_x = (int)(engine->psurface->w * fx);
            int tex_y = (int)(engine->psurface->h * fy);

            if (tex_x < 0) tex_x = 0;
            if (tex_x >= engine->psurface->w) tex_x = engine->psurface->w - 1;
            if (tex_y < 0) tex_y = 0;
            if (tex_y >= engine->psurface->h) tex_y = engine->psurface->h - 1;

            floor_x += floor_step_x;
            floor_y += floor_step_y;

            Uint32 color = tex_pixels[(tex_y * engine->psurface->w) + tex_x];
            engine->pixel_buffer[y * WIDTH + x] = color;
            engine->pixel_buffer[(HEIGHT - y - 1) * WIDTH + x] = 0x232323FF;

            x++;
        }
        y++;
    }
}
