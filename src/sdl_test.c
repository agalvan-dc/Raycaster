#include "../raycaster.h"


#define WHITE_COLOR 0xffffff
#define WIDTH 900
#define HEIGHT 600


int	main(void)
{
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
	return (1);
    SDL_Window *pwindow = SDL_CreateWindow("Ar - Raycaster", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);

    if (!pwindow)
	return (SDL_Quit(), 1);
    SDL_Surface *psurface = SDL_GetWindowSurface(pwindow);

    bool 	app_running = 1;
    int		cont = 0;
    while (app_running)
    {
	SDL_Event event;
	while(SDL_PollEvent(&event))
	{
	    switch (event.type)
	    {
		case SDL_QUIT:
		    app_running = 0;
		    break;
	    }
	}
	    SDL_Rect rect = {WIDTH/2, HEIGHT/2, 100 + cont++, 100 + cont};
	    SDL_FillRect(psurface, &rect, WHITE_COLOR);
	    SDL_UpdateWindowSurface(pwindow);
	    SDL_Delay(10);
    }
    SDL_DestroyWindow(pwindow);
    SDL_Quit();
    return (0);
}
