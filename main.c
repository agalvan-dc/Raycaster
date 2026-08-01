#include	"raycaster.h"

int    main(int argc, char **argv)
{
    t_maze	map;
    t_player	player;
    int		fd;

    if (argc != 2)
        return (write(2, "Error. Wrong number of arguments\n", 33), 1);
        
    fd = open(argv[1], O_RDONLY);
    if (fd < 0)
        return (write(2, "Error. Not a valid Field\n", 25), 1);
        
    if (!ft_parse_map(&map, fd))
    {
        close(fd);
        return (write(2, "Error parsing the map file\n", 27), 1);
    }
    close(fd);

    if (!ft_map_config(&map))
        return (write(2, "Error in loading the map... (bad config?)\n", 42), 1);
    srand(time(NULL));
    if (!maze_generator(&map))
	return (write(2, "Error in the maze generation...\n", 32), 1);
    ft_init_player(&player, map);

    free_grid(map.grid, map.height);
    return (0);
}
