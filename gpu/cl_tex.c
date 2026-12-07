/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cl_tex.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:25:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 18:25:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cl_internal.h"

static size_t	atlas_len(t_vars *vars)
{
	size_t	at;
	t_ppm	*t;
	int		i;
	int		l;

	at = 0;
	i = -1;
	while (vars->objects[++i].gtfm)
	{
		t = vars->objects[i].tex;
		l = -1;
		while (t && ++l < t->nlev)
		{
			t->goff[l] = at;
			at += (size_t)t->lw[l] * (size_t)t->lh[l] * 3;
		}
	}
	if (at > (size_t)INT_MAX)
		return (0);
	return (at);
}

static unsigned char	*build_atlas(t_vars *vars, size_t *len)
{
	unsigned char	*buf;
	t_ppm			*t;
	int				i;
	int				l;

	buf = NULL;
	*len = 0;
	if (vars->objects)
		*len = atlas_len(vars);
	if (*len > 0)
		buf = malloc(*len);
	i = -1;
	while (buf && vars->objects[++i].gtfm)
	{
		t = vars->objects[i].tex;
		l = -1;
		while (t && ++l < t->nlev)
			ft_memcpy(buf + t->goff[l], t->lev[l],
				(size_t)t->lw[l] * (size_t)t->lh[l] * 3);
	}
	return (buf);
}

static void	ensure_dummy(t_gpu *g)
{
	cl_int	err;
	int		i;

	i = -1;
	while (++i < g->ndevs)
	{
		if (g->devs[i].b_tex)
			continue ;
		g->tex_ok = 0;
		g->devs[i].b_tex = clCreateBuffer(g->devs[i].ctx, CL_MEM_READ_ONLY,
				4, NULL, &err);
	}
}

int	cl_upload_tex(t_gpu *g, t_vars *vars)
{
	unsigned char	*atlas;
	size_t			len;
	cl_int			err;
	int				i;

	atlas = build_atlas(vars, &len);
	g->tex_ok = (atlas != NULL);
	i = -1;
	while (atlas && ++i < g->ndevs)
		g->devs[i].b_tex = clCreateBuffer(g->devs[i].ctx,
				CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR, len, atlas, &err);
	free(atlas);
	ensure_dummy(g);
	if (atlas && !g->tex_ok)
		printf("[rt] OpenCL: textures too large for a device, flat colors\n");
	return (g->tex_ok);
}

void	cl_pack_tex(t_gpu_obj *o, t_object *e, int ok)
{
	t_ppm	*t;

	o->tex_off = 0;
	o->tex_w = 0;
	o->tex_h = 0;
	t = e->tex;
	if (!ok || !t || t->nlev <= 0 || e->pattern != PAT_PPM)
		return ;
	o->tex_off = (int)t->goff[t->lod];
	o->tex_w = t->lw[t->lod];
	o->tex_h = t->lh[t->lod];
}
