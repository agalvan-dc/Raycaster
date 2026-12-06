/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   presets.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: agalvan-@student.42.fr          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:00:00 by agalvan-          #+#    #+#             */
/*   Updated: 2026/12/05 00:00:00 by agalvan-         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#ifndef PRESETS_H
# define PRESETS_H

typedef struct s_preset
{
	const char	*name;
	int			width;
	int			height;
	int			rooms;
	int			hidden;
	int			complexity;
	int			theme;
	int			room_tex;
	int			seed;
}	t_preset;

#endif
