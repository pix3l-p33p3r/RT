/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launcher_ui.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:00:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:05:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static void	move_sel(t_launch *l, int step)
{
	if (l->col == 0)
		l->mode = (l->mode + step + LAUNCH_MODES) % LAUNCH_MODES;
	else if (l->col == 1)
		l->orow = (l->orow + step + LAUNCH_OPTS) % LAUNCH_OPTS;
	else
		l->scene = (l->scene + step + l->nscene) % l->nscene;
}

int	launcher_quit(t_launch *l)
{
	launcher_free(l);
	exit(0);
	return (0);
}

int	launcher_key(int key, t_launch *l)
{
	if (key == 65307)
		return (launcher_quit(l));
	if (key == 65293 || key == 65421)
		return (launcher_start(l), 0);
	l->msg = NULL;
	if (key == 65289 || key == 65363)
		l->col = (l->col + 1) % 3;
	else if (key == 65361)
		l->col = (l->col + 2) % 3;
	else if (key == 65362)
		move_sel(l, -1);
	else if (key == 65364)
		move_sel(l, 1);
	else if (key == 32 && l->col == 1)
		opt_cycle(l, l->orow, 1);
	launcher_draw(l);
	return (0);
}

static int	click_left(t_launch *l, int y)
{
	int	row;

	if (y >= 96 && y < 96 + LAUNCH_MODES * 44)
	{
		row = (y - 96) / 44;
		if (l->col == 0 && row == l->mode)
			return (1);
		l->mode = row;
		l->col = 0;
	}
	else if (y >= 308 && y < 308 + LAUNCH_OPTS * 30)
	{
		l->orow = (y - 308) / 30;
		l->col = 1;
		opt_cycle(l, l->orow, 1);
	}
	return (0);
}

int	launcher_click(int btn, int x, int y, t_launch *l)
{
	int	row;

	if (btn != 1)
		return (0);
	l->msg = NULL;
	if (x >= 20 && x < 270 && click_left(l, y))
		return (launcher_start(l), 0);
	if (x >= 290 && x < 780 && y >= 101 && y < 101 + l->nscene * 20)
	{
		row = (y - 101) / 20;
		if (l->col == 2 && row == l->scene)
			return (launcher_start(l), 0);
		l->scene = row;
		l->col = 2;
	}
	launcher_draw(l);
	return (0);
}
