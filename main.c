/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/08 04:36:04 by elel-yak          #+#    #+#             */
/*   Updated: 2026/11/23 01:58:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include "libft/libft.h"
#include "parsing/miniRT.h"
#include <string.h>

static int	past_frame_cap(t_vars *vars)
{
	if (vars->max_frames <= 0)
		return (0);
	if (vars->animate && getenv("RT_MAX_FRAMES")
		&& vars->tick >= vars->max_frames)
		return (1);
	if (!vars->animate && vars->frames >= vars->max_frames)
		return (1);
	return (0);
}

int	loop(t_vars *vars)
{
	char	*out;
	double	t0;

	if (past_frame_cap(vars))
	{
		out = getenv("RT_EXPORT_PATH");
		if (out && *out)
			export_ppm(vars, out);
		if (getenv("RT_MAX_FRAMES"))
			close_hook(vars);
		return (0);
	}
	if (vars->animate && !vars->anim_paused)
	{
		apply_scene_motion(vars);
		reset_accum(vars);
	}
	t0 = hud_now_sec();
	raytrace(vars);
	if (vars->animate && !vars->anim_paused)
		vars->tick += vars->anim_step;
	hud_update(vars, (hud_now_sec() - t0) * 1000.0);
	render(vars);
	return (0);
}

static void	init_env(t_vars *vars)
{
	char	*env;

	vars->use_gpu = (getenv("RT_USE_GPU")
			&& strcmp(getenv("RT_USE_GPU"), "1") == 0);
	env = getenv("RT_STEREO");
	if (env && atoi(env) >= 0 && atoi(env) <= 2)
		vars->stereo_mode = atoi(env);
	env = getenv("RT_FILTER");
	if (env && atoi(env) >= 0 && atoi(env) <= 3)
		vars->filter_mode = atoi(env);
	env = getenv("RT_MAX_FRAMES");
	vars->max_frames = 1337;
	if (env && atoi(env) > 0)
		vars->max_frames = atoi(env);
	vars->anim_step = 1;
	vars->hud.cpu_pct = -1;
	vars->hud.gpu_pct = -1;
	vars->hud.temp_c = -1;
	vars->hud.show = (getenv("RT_HUD")
			&& strcmp(getenv("RT_HUD"), "1") == 0);
}

static void	init_scene_and_mlx(t_vars *vars, char *path)
{
	init_env(vars);
	vars->len = 100;
	vars->objects = ft_calloc(vars->len + 1, sizeof(t_object));
	vars->len1 = 100;
	vars->lights = ft_calloc(vars->len1 + 1, sizeof(t_light));
	parse_ctx()->vars = vars;
	check_element(path);
	read_scenes(path, vars);
	capture_rest_pose(vars);
	vars->image = new_image();
	vars->buffer_img = calloc(WIDTH * HEIGHT, sizeof(t_vector));
	vars->mlx = mlx_init();
	vars->win = mlx_new_window(vars->mlx, WIDTH, HEIGHT, "rt");
	vars->mlx_img = new_mlx_img(vars);
	mlx_hook(vars->win, 4, 1L << 2, mouse_press, vars);
	mlx_hook(vars->win, 5, 1L << 3, mouse_release, vars);
	mlx_hook(vars->win, 6, 1L << 6, mouse_move, vars);
}

int	main(int ac, char **av)
{
	t_vars	vars;

	vars = (t_vars){0};
	if (ac == 1)
		return (run_launcher());
	if (ac == 2 && (strcmp(av[1], "-h") == 0 || strcmp(av[1], "--help") == 0))
		return (print_rt_help());
	if (ac != 2 || check_extention(av[1]) == 1)
		return (1);
	audio_start(&vars, av[1]);
	init_scene_and_mlx(&vars, av[1]);
	if (!gpu_init(&vars))
	{
		printf("[rt] CPU pthread renderer ready (%d threads)\n",
			rt_thread_count());
		fflush(stdout);
	}
	mlx_loop_hook(vars.mlx, loop, &vars);
	mlx_hook(vars.win, 2, 1L << 0, handle_keypress, &vars);
	mlx_hook(vars.win, 12, 1L << 15, expose_hook, &vars);
	mlx_hook(vars.win, 17, 1L << 0, close_hook, &vars);
	mlx_loop(vars.mlx);
	cleanup_vars(&vars);
	return (0);
}
