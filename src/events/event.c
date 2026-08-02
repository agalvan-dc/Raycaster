#include "../../raycaster.h"
    //move esta en update_player porque es estado,
    //sin embargo rotate esta en handle_events porque es evento

bool ft_update_player(t_engine *engine)
{
    const Uint8 *key_state;
    double      move_speed;
    double      new_x;
    double      new_y;

    key_state = SDL_GetKeyboardState(NULL);
    move_speed = 0.05;

    if (key_state[SDL_SCANCODE_W] || key_state[SDL_SCANCODE_UP])
    {
        new_x = engine->player.pos_x + engine->player.dir_x * move_speed;
        new_y = engine->player.pos_y + engine->player.dir_y * move_speed;

        if (engine->map->grid[(int)engine->player.pos_y][(int)new_x] != WALL)
            engine->player.pos_x = new_x;
        if (engine->map->grid[(int)new_y][(int)engine->player.pos_x] != WALL)
            engine->player.pos_y = new_y;
    }
    if (key_state[SDL_SCANCODE_S] || key_state[SDL_SCANCODE_DOWN])
    {
        new_x = engine->player.pos_x - engine->player.dir_x * move_speed;
        new_y = engine->player.pos_y - engine->player.dir_y * move_speed;

        if (engine->map->grid[(int)engine->player.pos_y][(int)new_x] != WALL)
            engine->player.pos_x = new_x;
        if (engine->map->grid[(int)new_y][(int)engine->player.pos_x] != WALL)
            engine->player.pos_y = new_y;
    }
    if (key_state[SDL_SCANCODE_D] || key_state[SDL_SCANCODE_RIGHT])
    {
        new_x = engine->player.pos_x - engine->player.dir_y * move_speed;
        new_y = engine->player.pos_y + engine->player.dir_x * move_speed;

        if (engine->map->grid[(int)engine->player.pos_y][(int)new_x] != WALL)
            engine->player.pos_x = new_x;
        if (engine->map->grid[(int)new_y][(int)engine->player.pos_x] != WALL)
            engine->player.pos_y = new_y;
    }
    if (key_state[SDL_SCANCODE_A] || key_state[SDL_SCANCODE_LEFT])
    {
        new_x = engine->player.pos_x + engine->player.dir_y * move_speed;
        new_y = engine->player.pos_y - engine->player.dir_x * move_speed;

        if (engine->map->grid[(int)engine->player.pos_y][(int)new_x] != WALL)
            engine->player.pos_x = new_x;
        if (engine->map->grid[(int)new_y][(int)engine->player.pos_x] != WALL)
            engine->player.pos_y = new_y;
    }

    if (engine->map->grid[(int)engine->player.pos_y][(int)engine->player.pos_x] == 'E')
    {
        ft_printf("\n========================================\n");
        ft_printf("                 ¡HONOR!                  \n");
        ft_printf("========================================\n\n");
        return (false);
    }

    return (true);
}

bool	ft_handle_events(t_engine *engine)
{
    SDL_Event	ev;
    double	rot_speed;
    double	old_dir_x;
    double	old_x_plane;
    double	sens;

    sens = 0.003;
    while (SDL_PollEvent(&ev))
    {
	if (ev.type == SDL_QUIT)
	    return false;
	if (ev.type == SDL_KEYDOWN)
	{
	    if (ev.key.keysym.sym == SDLK_ESCAPE)
		return false;
	}
	if (ev.type == SDL_MOUSEMOTION)
	{
            rot_speed = ev.motion.xrel * sens * -1;

            old_dir_x = engine->player.dir_x;
            old_x_plane = engine->player.x_plane;

            engine->player.dir_x = engine->player.dir_x * cos(rot_speed) - engine->player.dir_y * sin(rot_speed);
            engine->player.dir_y = old_dir_x * sin(rot_speed) + engine->player.dir_y * cos(rot_speed);

            engine->player.x_plane = engine->player.x_plane * cos(rot_speed) - engine->player.y_plane * sin(rot_speed);
            engine->player.y_plane = old_x_plane * sin(rot_speed) + engine->player.y_plane * cos(rot_speed);
	}
    }
    return true;
}
