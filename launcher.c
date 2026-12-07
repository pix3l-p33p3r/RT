/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launcher.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:00:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:05:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <unistd.h>

char	*mode_name(int i)
{
	if (i == 0)
		return ("CPU      ./rt");
	if (i == 1)
		return ("MT       ./rt-mt");
	if (i == 2)
		return ("GPU      ./rt-gpu");
	return ("GPU+MT   ./rt-gpu");
}

char	*mode_hint(int i)
{
	if (i == 0)
		return ("1 CPU thread, no OpenCL");
	if (i == 1)
		return ("all CPU cores (RT_THREADS)");
	if (i == 2)
		return ("dual-GPU OpenCL only");
	return ("GPUs + CPU threads share frames");
}

static char	*mode_bin(int i)
{
	if (i == 0)
		return ("./rt");
	if (i == 1)
		return ("./rt-mt");
	return ("./rt-gpu");
}

void	launcher_start(t_launch *l)
{
	char	path[300];
	char	*args[3];

	args[0] = mode_bin(l->mode);
	if (access(args[0], X_OK) != 0)
	{
		l->msg = "That binary is not built yet: run `make build`";
		launcher_draw(l);
		return ;
	}
	snprintf(path, sizeof(path), "scenes/%s", l->scenes[l->scene]);
	args[1] = path;
	args[2] = NULL;
	apply_launch_env(l);
	launcher_free(l);
	printf("[rt] launching %s %s\n", args[0], path);
	fflush(stdout);
	execv(args[0], args);
	perror("[rt] execv");
	exit(1);
}

int	run_launcher(void)
{
	t_launch	l;

	ft_bzero(&l, sizeof(l));
	if (!launcher_scan(&l))
		return (launcher_free(&l), print_rt_help(), 1);
	l.mlx = mlx_init();
	if (!l.mlx)
		return (launcher_free(&l), print_rt_help(), 1);
	l.win = mlx_new_window(l.mlx, WIDTH, HEIGHT, "RT launcher");
	l.img.img = mlx_new_image(l.mlx, WIDTH, HEIGHT);
	l.img.addr = mlx_get_data_addr(l.img.img, &l.img.bits_per_pixel,
			&l.img.line_length, &l.img.endian);
	l.mode = 1;
	l.col = 2;
	l.opt[3] = 1;
	mlx_hook(l.win, 2, 1L << 0, launcher_key, &l);
	mlx_hook(l.win, 4, 1L << 2, launcher_click, &l);
	mlx_hook(l.win, 17, 0, launcher_quit, &l);
	mlx_expose_hook(l.win, launcher_draw, &l);
	launcher_draw(&l);
	mlx_loop(l.mlx);
	return (0);
}
