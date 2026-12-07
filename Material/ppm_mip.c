/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ppm_mip.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 17:55:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 17:55:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main.h"

static unsigned char	avg4(unsigned char *s, size_t i, size_t row)
{
	return ((unsigned char)((s[i] + s[i + 3] + s[i + row] + s[i + row + 3])
		/ 4));
}

static int	half_level(t_ppm *p, int l)
{
	int		x;
	int		y;
	size_t	row;
	size_t	dst;

	p->lw[l + 1] = p->lw[l] / 2;
	p->lh[l + 1] = p->lh[l] / 2;
	p->lev[l + 1] = malloc((size_t)p->lw[l + 1] * p->lh[l + 1] * 3);
	if (!p->lev[l + 1])
		return (0);
	row = (size_t)p->lw[l] * 3;
	y = -1;
	while (++y < p->lh[l + 1])
	{
		x = -1;
		while (++x < p->lw[l + 1] * 3)
		{
			dst = (size_t)y * p->lw[l + 1] * 3 + x;
			p->lev[l + 1][dst] = avg4(p->lev[l],
					2 * y * row + (x / 3) * 6 + x % 3, row);
		}
	}
	return (1);
}

void	build_mips(t_ppm *p)
{
	p->lev[0] = p->rgb;
	p->lw[0] = p->w;
	p->lh[0] = p->h;
	p->nlev = 1;
	p->lod = 0;
	while (p->nlev < MAX_MIP && p->lw[p->nlev - 1] >= 16
		&& p->lh[p->nlev - 1] >= 8 && half_level(p, p->nlev - 1))
		p->nlev++;
}

static int	obj_lod(t_vars *vars, t_object *o)
{
	float	d;
	float	tpp;
	int		l;

	d = length(sub_vec(o->translation, vars->camera.origin));
	if (d < o->scale.x)
		d = o->scale.x;
	tpp = (float)o->tex->w / (2.0f * (float)M_PI * o->scale.x)
		* d * (2.0f * vars->camera.horizontal / (float)WIDTH);
	l = 0;
	while (tpp >= 1.5f && l + 1 < o->tex->nlev)
	{
		tpp *= 0.5f;
		l++;
	}
	return (l);
}

void	update_tex_lod(t_vars *vars)
{
	int	i;

	if (!vars->objects)
		return ;
	i = -1;
	while (vars->objects[++i].gtfm)
	{
		if (!vars->objects[i].tex)
			continue ;
		vars->objects[i].tex->lod = 0;
		if (vars->objects[i].type == SPHERE)
			vars->objects[i].tex->lod = obj_lod(vars, &vars->objects[i]);
	}
}
