/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   motion.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 22:20:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/11/24 22:40:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static void	bind_orbit(t_object *o)
{
	float	r;

	if (o->ecc < 0.0f)
		o->ecc = 0.0f;
	if (o->axis != 0.0f)
		return ;
	r = o->home.x * o->home.x + o->home.y * o->home.y;
	o->axis = sqrtf(r);
	o->phase = atan2f(o->home.y, o->home.x);
}

void	capture_rest_pose(t_vars *vars)
{
	int			i;
	t_object	*o;

	if (!vars->objects)
		return ;
	i = -1;
	while (vars->objects[++i].gtfm)
	{
		o = &vars->objects[i];
		o->home = o->translation;
		bind_orbit(o);
		if (o->orbit != 0.0f || o->drift != 0.0f)
			vars->animate = 1;
	}
}

static void	replace_gtfm(t_object *o)
{
	if (o->gtfm)
	{
		delete_matrix(o->gtfm[0]);
		delete_matrix(o->gtfm[1]);
		free(o->gtfm);
		o->gtfm = NULL;
	}
	o->gtfm = set_transform(o->translation, o->rotation, o->scale);
}

static void	pose_object(t_object *o, int tick)
{
	float		x;
	float		y;
	t_vector	p;

	plane_xy(o, tick, &x, &y);
	rot_peri(o, &x, &y);
	tilt_node(o, x, y, &p);
	o->translation.x = p.x + o->drift * (float)tick;
	o->translation.y = p.y;
	o->translation.z = o->home.z - p.z;
	replace_gtfm(o);
}

void	apply_scene_motion(t_vars *vars)
{
	int			i;
	t_object	*o;

	if (!vars->objects)
		return ;
	i = -1;
	while (vars->objects[++i].gtfm)
	{
		o = &vars->objects[i];
		if (o->orbit == 0.0f && o->drift == 0.0f)
			continue ;
		pose_object(o, vars->tick);
	}
}
