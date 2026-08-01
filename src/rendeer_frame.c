#include "../raycaster.h"

/* ==========================================
   EL MAIN (Punto de entrada de prueba)
   ========================================== */
int main(void)
{
    t_engine engine;
    t_maze test_map;
    int running = 1;
    SDL_Event event;

    // 1. CREAR UN MAPA DE PRUEBA
    char *mock_grid[] = {
        "########",
        "#......#",
        "#..#...#",
        "#......#",
        "########"
    };
    test_map.width = 8;
    test_map.height = 5;
    test_map.grid = mock_grid;
    engine.map = &test_map;

    // 2. INICIALIZAR EL JUGADOR (Adaptado a tu t_player)
    engine.player.pos_x = 1.5;
    engine.player.pos_y = 1.5;
    engine.player.dir_x = 1.0;
    engine.player.dir_y = 0.0;
    engine.player.x_plane = 0.0;
    engine.player.y_plane = 0.66;

    // 3. INICIALIZAR SDL (Asegúrate de que ft_init_engine asigne engine.pwindow y engine.prenderer)
    if (!ft_init_engine(&engine))
        return (1);

    // 4. EL BUCLE DE PRUEBA
    while (running)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
                running = 0;
            if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE)
                running = 0;
        }

        // Llamar a tu función de dibujado
        ft_render_frame(&engine);
    }

    // 5. LIMPIAR Y SALIR
    if (engine.prenderer)
        SDL_DestroyRenderer(engine.prenderer);
    if (engine.pwindow)
        SDL_DestroyWindow(engine.pwindow);
    SDL_Quit();
    
    return (0);
}
