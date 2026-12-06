/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu_seed.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

static int	g_generation = 0;

unsigned int	ft_menu_seed(void)
{
	unsigned int	seed;

	seed = (unsigned int)(time(NULL) ^ getpid());
	seed ^= (unsigned int)(g_generation * 2654435761u);
	g_generation++;
	return (seed);
}
