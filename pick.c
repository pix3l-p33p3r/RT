/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pick.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 17:05:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 17:05:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static t_ray	screen_ray(t_vars *vars, int x, int y)
{
	float	nx;
	float	ny;

	nx = ((float)x / ((float)WIDTH / 2.0f)) - 1.0f;
	ny = ((float)y / ((float)HEIGHT / 2.0f)) - 1.0f;
	return (generate_ray(nx, ny, &vars->camera));
}

void	pick_shape(t_vars *vars, int x, int y)
{
	t_ray	ray;
	t_info	info;

	ray = screen_ray(vars, x, y);
	ft_bzero(&info, sizeof(info));
	if (test_intersection(&ray, vars->objects, &info) && info.e
		&& !info.e->emit && info.e->type != PLANE && info.e->type != TRIANGLE)
	{
		vars->sel_obj = info.e;
		vars->drag_mode = 2;
	}
}

static void	retarget_orbit(t_vars *vars, t_object *sel)
{
	if (sel->orbit == 0.0f)
		return ;
	sel->axis = sqrtf(sel->translation.x * sel->translation.x
			+ sel->translation.y * sel->translation.y);
	sel->phase = atan2f(sel->translation.y, sel->translation.x)
		- sel->peri - sel->node - sel->orbit * (float)vars->tick;
	sel->ecc = 0.0f;
}

void	drag_shape(t_vars *vars, int x, int y)
{
	t_ray		ray;
	t_object	*sel;
	float		t;

	sel = vars->sel_obj;
	ray = screen_ray(vars, x, y);
	if (fabsf(ray.direction.z) <= 0.0001f)
		return ;
	t = (sel->translation.z - ray.point1.z) / ray.direction.z;
	if (t <= 0.1f || t >= 500.0f)
		return ;
	sel->translation.x = ray.point1.x + ray.direction.x * t;
	sel->translation.y = ray.point1.y + ray.direction.y * t;
	sel->home.x = sel->translation.x;
	sel->home.y = sel->translation.y;
	retarget_orbit(vars, sel);
	if (sel->gtfm)
	{
		delete_matrix(sel->gtfm[0]);
		delete_matrix(sel->gtfm[1]);
		free(sel->gtfm);
	}
	sel->gtfm = set_transform(sel->translation, sel->rotation, sel->scale);
	gpu_sync_motion(vars);
	reset_accum(vars);
}
