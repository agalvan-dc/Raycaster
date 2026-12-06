/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture_bmp.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	ft_le(const unsigned char *p, int n)
{
	uint32_t	v;
	int			i;

	v = 0;
	i = n - 1;
	while (i >= 0)
	{
		v = (v << 8) | p[i];
		i--;
	}
	return (v);
}

static int	ft_bmp_read(t_bmp *b, const char *path)
{
	char	hdr[54];
	int		fd;
	int		got;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		return (0);
	got = read(fd, hdr, 54);
	close(fd);
	if (got != 54 || hdr[0] != 'B' || hdr[1] != 'M')
		return (0);
	b->offset = ft_le((const unsigned char *)hdr + 10, 4);
	b->width = (int)ft_le((const unsigned char *)hdr + 18, 4);
	b->height = (int)ft_le((const unsigned char *)hdr + 22, 4);
	b->bpp = (int)ft_le((const unsigned char *)hdr + 28, 2);
	b->row_size = ((b->width * b->bpp / 8) + 3) & ~3;
	if (b->width < 1 || b->height < 1
		|| (b->bpp != 24 && b->bpp != 32))
		return (0);
	return (1);
}

static void	ft_bmp_copy(t_bmp *b, t_texture *tex, char *data)
{
	int		x;
	int		y;
	int		sx;
	int		sy;
	char	*p;

	y = 0;
	while (y < tex->height)
	{
		x = 0;
		while (x < tex->width)
		{
			sx = x * b->width / TEX_SIZE;
			sy = y * b->height / TEX_SIZE;
			p = data + (b->height - 1 - sy) * b->row_size
				+ sx * (b->bpp / 8);
			tex->pixels[y * tex->width + x] = ft_rgb((unsigned char)p[2],
					(unsigned char)p[1], (unsigned char)p[0]);
			x++;
		}
		y++;
	}
}

static int	ft_bmp_read_data(t_bmp *b, char **data, const char *path)
{
	int		fd;
	ssize_t	got;

	*data = malloc((size_t)b->row_size * (size_t)b->height);
	if (!*data)
		return (0);
	fd = open(path, O_RDONLY);
	if (fd < 0)
	{
		free(*data);
		return (0);
	}
	lseek(fd, b->offset, SEEK_SET);
	got = read(fd, *data, (size_t)b->row_size * (size_t)b->height);
	close(fd);
	if (got < b->row_size * b->height)
	{
		free(*data);
		return (0);
	}
	return (1);
}

int	ft_load_bmp(t_texture *texture, const char *path)
{
	t_bmp	b;
	char	*data;

	if (!ft_bmp_read(&b, path))
		return (0);
	if (!ft_bmp_read_data(&b, &data, path))
		return (0);
	if (!ft_texture_new(texture, TEX_SIZE, TEX_SIZE))
	{
		free(data);
		return (0);
	}
	ft_bmp_copy(&b, texture, data);
	free(data);
	return (1);
}
