/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:52:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 14:52:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	hud_update(t_vars *vars, double dt_ms)
{
	if (dt_ms < 0.001)
		dt_ms = 0.001;
	if (vars->hud.ms <= 0.0)
		vars->hud.ms = dt_ms;
	else
		vars->hud.ms = vars->hud.ms * 0.8 + dt_ms * 0.2;
	vars->hud.fps = 1000.0 / vars->hud.ms;
	if (vars->hud.show)
		hud_poll_sys(&vars->hud);
}

static void	hud_bar_init(t_vars *vars)
{
	char			*addr;
	int				p[3];
	int				x;
	int				y;
	unsigned int	c;

	vars->hud.bar = mlx_new_image(vars->mlx, WIDTH, 44);
	if (!vars->hud.bar)
		return ;
	addr = mlx_get_data_addr(vars->hud.bar, &p[0], &p[1], &p[2]);
	y = 0;
	while (y < 44)
	{
		c = 0x0010141C;
		if (y == 43)
			c = 0x0000D4AA;
		x = 0;
		while (x < WIDTH)
		{
			*(unsigned int *)(addr + y * p[1] + x * (p[0] / 8)) = c;
			x++;
		}
		y++;
	}
}

static void	hud_fmt_line1(t_vars *vars, char *buf, size_t sz)
{
	char	s[4][24];

	if (vars->use_gpu && vars->gpu_ok && getenv("RT_HYBRID")
		&& getenv("RT_HYBRID")[0] == '1')
		snprintf(s[0], 24, "GPU+MT (%dT)", rt_thread_count());
	else if (vars->use_gpu && vars->gpu_ok)
		snprintf(s[0], 24, "GPU (OpenCL)");
	else
		snprintf(s[0], 24, "CPU (%dT)", rt_thread_count());
	snprintf(s[1], 24, "N/A");
	if (vars->hud.cpu_pct >= 0)
		snprintf(s[1], 24, "%d%%", vars->hud.cpu_pct);
	snprintf(s[2], 24, "N/A");
	if (vars->hud.gpu_pct >= 0)
		snprintf(s[2], 24, "%d%%", vars->hud.gpu_pct);
	snprintf(s[3], 24, "N/A");
	if (vars->hud.temp_c >= 0)
		snprintf(s[3], 24, "%dC", vars->hud.temp_c);
	snprintf(buf, sz,
		"FPS: %.1f (%.1fms) | %s | CPU: %s | GPU: %s | TMP: %s",
		vars->hud.fps, vars->hud.ms, s[0], s[1], s[2], s[3]);
}

void	hud_draw(t_vars *vars)
{
	char		line1[160];
	char		line2[160];
	const char	*st;

	if (!vars->hud.show || !vars->mlx || !vars->win)
		return ;
	if (!vars->hud.bar)
		hud_bar_init(vars);
	if (!vars->hud.bar)
		return ;
	mlx_put_image_to_window(vars->mlx, vars->win, vars->hud.bar, 0, 0);
	hud_fmt_line1(vars, line1, sizeof(line1));
	st = "OFF";
	if (vars->stereo_mode == 1)
		st = "ANAG";
	else if (vars->stereo_mode == 2)
		st = "SBS";
	snprintf(line2, sizeof(line2),
		"SPP: %d | RES: %dx%d | STEREO: %s | CAM: (%.1f, %.1f, %.1f) | [K] HUD",
		vars->frames, WIDTH, HEIGHT, st, vars->camera.origin.x,
		vars->camera.origin.y, vars->camera.origin.z);
	mlx_string_put(vars->mlx, vars->win, 10, 16, 0x0000FFAA, line1);
	mlx_string_put(vars->mlx, vars->win, 10, 34, 0x00D8E2EC, line2);
}

void	hud_destroy(t_vars *vars)
{
	if (vars->mlx && vars->hud.bar)
	{
		mlx_destroy_image(vars->mlx, vars->hud.bar);
		vars->hud.bar = NULL;
	}
}
