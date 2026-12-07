/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launcher_opt.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:05:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:05:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static char	*opt_label(int row)
{
	if (row == 0)
		return ("HUD");
	if (row == 1)
		return ("Stereo");
	if (row == 2)
		return ("Filter");
	return ("Audio");
}

static char	*opt_value(int row, int v)
{
	if ((row == 0 || row == 3) && v == 0)
		return ("< OFF >");
	if (row == 0 || row == 3)
		return ("< ON >");
	if (row == 1 && v == 0)
		return ("< MONO >");
	if (row == 1 && v == 1)
		return ("< ANAGLYPH >");
	if (row == 1)
		return ("< SIDE-BY-SIDE >");
	if (v == 0)
		return ("< OFF >");
	if (v == 1)
		return ("< SEPIA >");
	if (v == 2)
		return ("< GRAYSCALE >");
	return ("< CARTOON >");
}

void	opt_cycle(t_launch *l, int row, int step)
{
	int	n;

	n = 2 + row;
	if (row == 3)
		n = 2;
	l->opt[row] = (l->opt[row] + step + n) % n;
}

void	apply_launch_env(t_launch *l)
{
	char	v[2];

	v[1] = '\0';
	v[0] = (char)('0' + l->opt[0]);
	setenv("RT_HUD", v, 1);
	v[0] = (char)('0' + l->opt[1]);
	setenv("RT_STEREO", v, 1);
	v[0] = (char)('0' + l->opt[2]);
	setenv("RT_FILTER", v, 1);
	v[0] = (char)('0' + l->opt[3]);
	setenv("RT_AUDIO", v, 1);
	if (l->mode == 3)
		setenv("RT_HYBRID", "1", 1);
	else
		unsetenv("RT_HYBRID");
}

void	draw_options(t_launch *l)
{
	int	r;
	int	color;

	mlx_string_put(l->mlx, l->win, 30, 296, 0x8B949E, "OPTIONS");
	r = -1;
	while (++r < LAUNCH_OPTS)
	{
		color = 0x58A6FF;
		if (l->col == 1 && r == l->orow)
			color = 0xFFFFFF;
		mlx_string_put(l->mlx, l->win, 36, 324 + r * 30, 0xE6EDF3,
			opt_label(r));
		mlx_string_put(l->mlx, l->win, 120, 324 + r * 30, color,
			opt_value(r, l->opt[r]));
	}
}
