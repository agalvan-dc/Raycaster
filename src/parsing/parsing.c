#include "../../raycaster.h"

int ft_maze_config(t_maze *m)
{
    float w_half;
    float h_half;

    if (m->width <= 0 || m->height <= 0)
        return (0);
    w_half = m->width / 2.0f;
    h_half = m->height / 2.0f;
    if (m->entry_x < -w_half || m->entry_x > w_half)
        return (0);
    if (m->entry_y < -h_half || m->entry_y > h_half)
        return (0);
    if (m->exit_x < -w_half || m->exit_x > w_half)
        return (0);
    if (m->exit_y < -h_half || m->exit_y > h_half)
        return (0);
    return (1);
}

void ft_init_maze_struct(t_maze *m)
{
    m->grid = NULL;
    m->width = -1;
    m->height = -1;
    m->entry_x = 0.0f;
    m->entry_y = 0.0f;
    m->exit_x = 0.0f;
    m->exit_y = 0.0f;
    m->is_perfect = false;
}

static int ft_set_maze_val(t_maze *m, char **s)
{
    if (!ft_strncmp(s[0], "Width", 6))
        m->width = ft_atoi(s[1]);
    else if (!ft_strncmp(s[0], "Height", 7))
        m->height = ft_atoi(s[1]);
    else if (!ft_strncmp(s[0], "entry_x", 8))
        m->entry_x = ft_atof(s[1]);
    else if (!ft_strncmp(s[0], "entry_y", 8))
        m->entry_y = ft_atof(s[1]);
    else if (!ft_strncmp(s[0], "exit_x", 7))
        m->exit_x = ft_atof(s[1]);
    else if (!ft_strncmp(s[0], "exit_y", 7))
        m->exit_y = ft_atof(s[1]);
    else
        return (0);
    return (1);
}

int ft_assign_maze_value(t_maze *m, char *str)
{
    char    **split;
    int     valid;

    split = ft_split(str, ' ');
    if (!split || !split[0] || !split[1])
    {
        if (split)
            ft_free_all(split);
        return (1);
    }
    valid = ft_set_maze_val(m, split);
    ft_free_all(split);
    return (valid);
}

int ft_parse_map(t_maze *m, int fd)
{
    char    *str;

    ft_init_maze_struct(m);
    str = get_next_line(fd);
    while (str)
    {
        if (!ft_assign_maze_value(m, str))
        {
            free(str);
            return (0);
        }
        free(str);
        str = get_next_line(fd);
    }
    return (1);
}
