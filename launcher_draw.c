/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launcher_draw.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:00:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:05:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static void	fill_rect(t_data *img, int x0, int y0, int wh_color[3])
{
	int	x;
	int	y;

	y = y0 - 1;
	while (++y < y0 + wh_color[1] && y < HEIGHT)
	{
		x = x0 - 1;
		while (++x < x0 + wh_color[0] && x < WIDTH)
			my_mlx_put_pixel(img, x, y, (unsigned int)wh_color[2]);
	}
}

static void	highlight(t_launch *l, int xy[2], int w, int h_col[2])
{
	int	box[3];

	box[0] = w;
	box[1] = h_col[0];
	box[2] = 0x30363D;
	if (l->col == h_col[1])
		box[2] = 0x1F6FEB;
	fill_rect(&l->img, xy[0], xy[1], box);
}

static void	draw_boxes(t_launch *l)
{
	fill_rect(&l->img, 0, 0, (int [3]){WIDTH, HEIGHT, 0x0D1117});
	fill_rect(&l->img, 20, 80, (int [3]){250, 500, 0x161B22});
	fill_rect(&l->img, 290, 80, (int [3]){490, 500, 0x161B22});
	highlight(l, (int [2]){28, 96 + l->mode * 44}, 234, (int [2]){40, 0});
	highlight(l, (int [2]){28, 308 + l->orow * 30}, 234, (int [2]){24, 1});
	highlight(l, (int [2]){298, 101 + l->scene * 20}, 474, (int [2]){19, 2});
}

static void	draw_text(t_launch *l)
{
	int	i;

	mlx_string_put(l->mlx, l->win, 30, 36, 0x58A6FF,
		"RT LAUNCHER   pick a mode, options and a scene, then Enter");
	mlx_string_put(l->mlx, l->win, 30, 92, 0x8B949E, "MODE");
	mlx_string_put(l->mlx, l->win, 300, 92, 0x8B949E, "SCENE");
	i = -1;
	while (++i < LAUNCH_MODES)
	{
		mlx_string_put(l->mlx, l->win, 36, 112 + i * 44, 0xE6EDF3,
			mode_name(i));
		mlx_string_put(l->mlx, l->win, 36, 128 + i * 44, 0x8B949E,
			mode_hint(i));
	}
	i = -1;
	while (++i < l->nscene)
		mlx_string_put(l->mlx, l->win, 306, 115 + i * 20, 0xE6EDF3,
			l->scenes[i]);
	mlx_string_put(l->mlx, l->win, 30, 594, 0x8B949E,
		"Tab/Left/Right column  Up/Down select  Space change option  "
		"Enter / 2nd click start  Esc quit");
	if (l->msg)
		mlx_string_put(l->mlx, l->win, 30, 62, 0xF85149, l->msg);
}

int	launcher_draw(t_launch *l)
{
	if (!l->win)
		return (0);
	draw_boxes(l);
	mlx_put_image_to_window(l->mlx, l->win, l->img.img, 0, 0);
	draw_text(l);
	draw_options(l);
	return (0);
}
