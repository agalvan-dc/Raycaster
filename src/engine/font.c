/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   font.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static uint32_t	*ft_font_data(void)
{
	static uint32_t	data[50] = {
		0x00E8C62E, 0x00E21184, 0x01F20A2E, 0x00E0982E, 0x002FA8C2, 0x01E0FA1F,
		0x00E8FA0E, 0x0082083F, 0x00E8BA2E, 0x00E0BE2E, 0x0118FE2E, 0x01E8FA3E,
		0x00E8C22E, 0x01C9465C, 0x01F87A1F, 0x01087A1F, 0x00F8DE0E, 0x0118FE31,
		0x00E2108E, 0x00C90847, 0x01197251, 0x01F84210, 0x0118D771, 0x0119D731,
		0x00E8C62E, 0x01087A3E, 0x00D9562E, 0x01197A3E, 0x01E0BA0F, 0x0042109F,
		0x00E8C631, 0x00454631, 0x011DD631, 0x01151151, 0x00421151, 0x01F4105F,
		0x00020080, 0x00020000, 0x00003800, 0x01041041, 0x00023880, 0x01141051,
		0x00401084, 0x00020A2E, 0x00000000, 0x00820888, 0x00222082, 0x00221082,
		0x00821088, 0x00000084,
	};

	return (data);
}

static int	ft_glyph_index(char c)
{
	static const char	*punct = ":.-/+%!?";
	int					i;
	char				lower;

	if (c >= '0' && c <= '9')
		return (c - '0');
	lower = c;
	if (c >= 'A' && c <= 'Z')
		lower = c + 32;
	if (lower >= 'a' && lower <= 'z')
		return (10 + lower - 'a');
	i = 0;
	while (punct[i])
	{
		if (punct[i] == c)
			return (36 + i);
		i++;
	}
	return (44);
}

int	ft_glyph_row(char c, int row)
{
	uint32_t	*data;
	int			idx;

	data = ft_font_data();
	if (row < 0 || row > 4)
		return (0);
	idx = ft_glyph_index(c);
	return ((int)((data[idx] >> (row * 5)) & 31));
}

static void	ft_draw_glyph(t_engine *engine, char c, t_text style)
{
	int	row;
	int	col;
	int	bits;

	row = 0;
	while (row < 5)
	{
		bits = ft_glyph_row(c, row);
		col = 0;
		while (col < 5)
		{
			if (bits & (1 << (4 - col)))
				ft_fill_rect(engine, ft_rect(style.x + col * style.scale,
						style.y + row * style.scale, style.scale,
						style.scale), style.color);
			col++;
		}
		row++;
	}
}

void	ft_draw_text(t_engine *engine, const char *text, t_text style)
{
	int	i;

	i = 0;
	while (text[i])
	{
		ft_draw_glyph(engine, text[i], style);
		style.x += 6 * style.scale;
		i++;
	}
}
