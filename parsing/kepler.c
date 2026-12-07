/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kepler.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 22:40:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/11/24 22:40:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static float	solve_kepler(float mean, float ecc)
{
	float	e;
	float	d;
	int		n;

	e = mean;
	n = 0;
	while (n < 8)
	{
		d = 1.0f - ecc * cosf(e);
		e = e - (e - ecc * sinf(e) - mean) / d;
		n++;
	}
	return (e);
}

void	plane_xy(t_object *o, int tick, float *x, float *y)
{
	float	m;
	float	e;
	float	s;

	m = o->phase + o->orbit * (float)tick;
	e = solve_kepler(m, o->ecc);
	s = sqrtf(1.0f - o->ecc * o->ecc);
	*x = o->axis * (cosf(e) - o->ecc);
	*y = o->axis * s * sinf(e);
}

void	rot_peri(t_object *o, float *x, float *y)
{
	float	c;
	float	s;
	float	xr;
	float	yr;

	c = cosf(o->peri);
	s = sinf(o->peri);
	xr = *x * c - *y * s;
	yr = *x * s + *y * c;
	*x = xr;
	*y = yr;
}

void	tilt_node(t_object *o, float x1, float y1, t_vector *p)
{
	float	c;
	float	s;
	float	ci;
	float	y2;

	c = cosf(o->node);
	s = sinf(o->node);
	ci = cosf(o->incl);
	y2 = y1 * ci;
	p->x = x1 * c - y2 * s;
	p->y = x1 * s + y2 * c;
	p->z = y1 * sinf(o->incl);
}
