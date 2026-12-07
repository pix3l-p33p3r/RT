/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:54:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 16:54:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

int	mouse_press(int btn, int x, int y, t_vars *vars)
{
	if (btn == 1)
	{
		vars->drag_mode = 1;
		vars->drag_x = x;
		vars->drag_y = y;
	}
	else if (btn == 3)
		pick_shape(vars, x, y);
	return (0);
}

int	mouse_release(int btn, int x, int y, t_vars *vars)
{
	(void)x;
	(void)y;
	if (btn == 1 || btn == 3)
	{
		vars->drag_mode = 0;
		vars->sel_obj = NULL;
	}
	return (0);
}

static void	apply_look(t_camera *cam, float ay, float ap)
{
	t_vector	next;

	next.x = cam->cam_w.x * cosf(ay) - cam->cam_w.y * sinf(ay);
	next.y = cam->cam_w.x * sinf(ay) + cam->cam_w.y * cosf(ay);
	next.z = cam->cam_w.z;
	cam->cam_w = normalized(next);
	rebuild_camera(cam);
	next = normalized(add_vec(scale_vec(cam->cam_w, cosf(ap)),
				scale_vec(cam->cam_v, sinf(ap))));
	if (fabsf(next.z) < 0.99f)
		cam->cam_w = next;
	rebuild_camera(cam);
}

int	mouse_move(int x, int y, t_vars *vars)
{
	int	dx;
	int	dy;

	if (vars->drag_mode == 2 && vars->sel_obj)
	{
		drag_shape(vars, x, y);
		return (0);
	}
	if (vars->drag_mode != 1)
		return (0);
	dx = x - vars->drag_x;
	dy = y - vars->drag_y;
	vars->drag_x = x;
	vars->drag_y = y;
	if (dx == 0 && dy == 0)
		return (0);
	apply_look(&vars->camera, -dx * 0.004f, -dy * 0.004f);
	reset_accum(vars);
	return (0);
}

void	handle_anim_key(int keycode, t_vars *vars)
{
	if (keycode == 32)
	{
		vars->anim_paused = !vars->anim_paused;
		if (vars->anim_paused)
			printf("[rt] Anim: Paused\n");
		else
			printf("[rt] Anim: Playing\n");
	}
	else if ((keycode == 61 || keycode == 65451) && vars->anim_step < 16)
	{
		vars->anim_step *= 2;
		printf("[rt] Anim speed: %dx\n", vars->anim_step);
	}
	else if ((keycode == 45 || keycode == 65453) && vars->anim_step > 1)
	{
		vars->anim_step /= 2;
		printf("[rt] Anim speed: %dx\n", vars->anim_step);
	}
	fflush(stdout);
}
