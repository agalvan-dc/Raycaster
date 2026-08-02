#include "../../raycaster.h"

void	ft_game_loop(t_engine *engine)
{
    Uint32	frame_start;
    int		frame_time;
    bool 	game_running;

    game_running = true;
    if (!ft_init_engine(engine))
       return ;
    while (game_running)
    {
	frame_start = SDL_GetTicks();
	game_running = ft_handle_events(engine);
	if (game_running)
	    game_running = ft_update_player(engine);
	ft_render_frame(engine);
	ft_render_minimap(engine);
	SDL_RenderPresent(engine->prenderer);
	frame_time = SDL_GetTicks() - frame_start;
	if (frame_time < 16)
	    SDL_Delay(16 - frame_time);
    }
    if (engine->screen_texture)
	SDL_DestroyTexture(engine->screen_texture);
    SDL_FreeSurface(engine->psurface);
    SDL_DestroyRenderer(engine->prenderer);
    SDL_DestroyWindow(engine->pwindow);
    SDL_Quit();
}
