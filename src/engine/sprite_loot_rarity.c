/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_loot_rarity.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "raycaster.h"

int	ft_loot_rarity_roll(t_engine *engine)
{
	int	roll;

	roll = rand() % 100;
	if (engine->level >= 4)
		roll -= 10;
	if (roll < 0)
		roll = 0;
	if (roll < 60)
		return (RARITY_COMMON);
	if (roll < 90)
		return (RARITY_RARE);
	return (RARITY_EPIC);
}

const char	*ft_loot_rarity_name(int rarity)
{
	if (rarity == RARITY_RARE)
		return ("RARE");
	if (rarity == RARITY_EPIC)
		return ("EPIC");
	return ("COMMON");
}
