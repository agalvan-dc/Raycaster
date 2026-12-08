/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   test_logic.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/08 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include <string.h>
#include "raycaster.h"

static int	g_fail;

static void	ft_check(int condition, const char *name)
{
	if (condition)
		return ;
	printf("FAIL %s\n", name);
	g_fail = 1;
}

static void	ft_test_objectives(void)
{
	t_engine	e;

	memset(&e, 0, sizeof(e));
	e.game_mode = MODE_CAMPAIGN;
	e.enemies_total = 10;
	e.level = 1;
	ft_objective_init(&e);
	ft_check(e.objective == OBJ_HUNT, "level 1 is hunt");
	ft_check(e.obj_target == 5, "hunt target scales");
	ft_objective_add(&e, 1);
	ft_check(e.obj_progress == 1, "hunt counts kills");
	e.level = 2;
	ft_objective_init(&e);
	ft_check(e.objective == OBJ_SCAVENGE, "level 2 is scavenge");
	ft_check(e.obj_target == 3, "scavenge target scales");
	ft_check(ft_xp_next(1) == 100, "xp level 1");
	ft_check(ft_xp_next(2) == 160, "xp level 2");
	e.player.points = 3;
	ft_check(ft_skill_available(&e, 0), "root is available");
	ft_check(!ft_skill_available(&e, 1), "child is gated");
	e.player.skills = 1;
	ft_check(ft_skill_buy(&e, 1), "child can be bought");
	ft_check(ft_skill_has(&e, 1), "child is stored");
}

static void	ft_test_boss(void)
{
	t_engine	e;

	memset(&e, 0, sizeof(e));
	e.game_mode = MODE_CAMPAIGN;
	e.level = 3;
	e.sprite_count = 1;
	e.sprite_list[0].active = 1;
	e.sprite_list[0].type = SPR_WARDEN;
	ft_objective_init(&e);
	ft_check(e.objective == OBJ_BOSS, "level 3 is boss");
	ft_check(!ft_objective_ready(&e), "boss gate starts closed");
	ft_objective_add(&e, 1);
	ft_check(!e.obj_done, "normal kill never clears boss");
	ft_objective_add(&e, 99);
	ft_check(ft_objective_ready(&e), "boss kill clears objective");
	memset(&e, 0, sizeof(e));
	e.objective = OBJ_BOSS;
	e.obj_target = 1;
	ft_objective_boss_gate(&e);
	ft_check(ft_objective_ready(&e), "missing boss does not softlock");
}

static void	ft_test_content(void)
{
	t_engine	e;
	int			i;
	int			rarity;

	memset(&e, 0, sizeof(e));
	ft_check(ENEMY_TYPE_COUNT == 7, "seven enemy types");
	ft_check(ft_is_enemy_type(SPR_WARDEN), "warden is an enemy");
	ft_check(!ft_is_enemy_type(SPR_PROJECTILE), "projectile is not enemy");
	ft_check(ft_is_boss_type(SPR_WARDEN), "warden is boss");
	ft_check(ft_enemy_info(SPR_WARDEN)->health
		> ft_enemy_info(SPR_SENTINEL)->health, "warden is tougher");
	i = 0;
	while (i < 100)
	{
		rarity = ft_loot_rarity_roll(&e);
		ft_check(rarity >= 0 && rarity < RARITY_COUNT, "rarity range");
		i++;
	}
}

int	main(void)
{
	g_fail = 0;
	ft_test_objectives();
	ft_test_boss();
	ft_test_content();
	if (g_fail)
		return (1);
	printf("logic tests: OK\n");
	return (0);
}
