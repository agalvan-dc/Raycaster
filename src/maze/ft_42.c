/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_42.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "maze.h"

void	set_42_blocks(t_maze *m, int wc, int hc)
{
	m->grid[hc][wc - 1] = F_TWO;
	m->grid[hc][wc - 2] = F_TWO;
	m->grid[hc][wc - 3] = F_TWO;
	m->grid[hc - 1][wc - 3] = F_TWO;
	m->grid[hc - 2][wc - 3] = F_TWO;
	m->grid[hc + 1][wc - 1] = F_TWO;
	m->grid[hc + 2][wc - 1] = F_TWO;
	m->grid[hc][wc + 1] = F_TWO;
	m->grid[hc][wc + 2] = F_TWO;
	m->grid[hc][wc + 3] = F_TWO;
	m->grid[hc + 2][wc + 1] = F_TWO;
	m->grid[hc + 2][wc + 2] = F_TWO;
	m->grid[hc + 2][wc + 3] = F_TWO;
	m->grid[hc + 1][wc + 1] = F_TWO;
	m->grid[hc - 2][wc + 1] = F_TWO;
	m->grid[hc - 2][wc + 2] = F_TWO;
	m->grid[hc - 2][wc + 3] = F_TWO;
	m->grid[hc - 1][wc + 3] = F_TWO;
}

void	set_42_empty(t_maze *m, int wc, int hc)
{
	m->grid[hc][wc] = EMPTY;
	m->grid[hc + 1][wc] = EMPTY;
	m->grid[hc + 2][wc] = EMPTY;
	m->grid[hc + 1][wc + 2] = EMPTY;
	m->grid[hc - 1][wc + 2] = EMPTY;
	m->grid[hc - 1][wc - 2] = EMPTY;
	m->grid[hc - 2][wc - 2] = EMPTY;
	m->grid[hc + 1][wc - 2] = EMPTY;
	m->grid[hc + 2][wc - 2] = EMPTY;
	m->grid[hc - 1][wc - 1] = EMPTY;
	m->grid[hc - 1][wc + 1] = EMPTY;
	m->grid[hc + 1][wc + 3] = EMPTY;
}

void	put_ft_in_maze(t_maze *m)
{
	int	wc;
	int	hc;

	if (m->width >= 9 && m->height >= 9)
	{
		wc = m->width / 2;
		hc = m->height / 2;
		set_42_blocks(m, wc, hc);
		set_42_empty(m, wc, hc);
	}
}
