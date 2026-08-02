#include "../../raycaster.h"

void	ft_game_loop(t_engine *engine)
{
    bool 	game_running;

    game_running = true;
    if (!ft_init_engine(engine))
       return ;
    while (game_running)
    {
	game_running = ft_handle_events(engine);
	if (game_running)
	    game_running = ft_update_player(engine);
	ft_render_frame(engine);
	ft_render_minimap(engine);
	SDL_RenderPresent(engine->prenderer);
    }
    SDL_FreeSurface(engine->psurface);
    SDL_DestroyRenderer(engine->prenderer);
    SDL_DestroyWindow(engine->pwindow);
    SDL_Quit();
}
