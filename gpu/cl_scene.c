/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cl_scene.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/23 00:28:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/11/23 00:28:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cl_internal.h"

void	cl_pack_cam(t_gpu_cam *c, t_vars *vars)
{
	t_camera	*cam;

	cam = &vars->camera;
	ft_memcpy(c->origin, &cam->origin, sizeof(float) * 3);
	ft_memcpy(c->center, &cam->screen_center, sizeof(float) * 3);
	ft_memcpy(c->u, &cam->screen_u, sizeof(float) * 3);
	ft_memcpy(c->v, &cam->screen_v, sizeof(float) * 3);
	ft_memcpy(c->cam_u, &cam->cam_u, sizeof(float) * 3);
	c->horizontal = cam->horizontal;
	c->aspect = cam->aspect_ratio;
	c->stereo_mode = vars->stereo_mode;
}

static void	pack_obj(t_gpu_obj *o, t_object *e)
{
	o->type = e->type;
	ft_memcpy(o->pos, &e->translation, sizeof(float) * 3);
	ft_memcpy(o->axis, &e->d_normal, sizeof(float) * 3);
	ft_memcpy(o->v2, &e->scale, sizeof(float) * 3);
	ft_memcpy(o->color, &e->base_color, sizeof(float) * 3);
	o->radius = e->radius;
	o->height = e->height;
	o->shininess = 0.0f;
	if (e->has_material && (e->pattern != PAT_PPM || e->mirror > 0.0f))
		o->shininess = e->shininess;
	o->reflectivity = e->reflectivity;
	o->mirror = e->mirror;
	o->transp = e->transp;
	o->ior = fmaxf(e->ior, 1.0f);
	o->pattern = e->pattern + (e->no_cast * (6 - e->pattern));
	if (e->emit)
		o->pattern = 5;
	o->bump = e->bump;
	o->is_neg = e->is_neg;
	if (e->type == SPHERE)
		o->radius = e->scale.x;
}

void	pack_scene(t_gpu *g, t_vars *vars, t_gpu_scene *sc)
{
	int	i;

	g->nobj = vars->pos;
	if (g->nobj > MAX_GPU_OBJS)
		g->nobj = MAX_GPU_OBJS;
	g->nlight = vars->pos1;
	if (g->nlight > 32)
		g->nlight = 32;
	i = -1;
	while (++i < g->nobj)
	{
		pack_obj(&sc->objs[i], &vars->objects[i]);
		cl_pack_tex(&sc->objs[i], &vars->objects[i], g->tex_ok);
	}
	i = -1;
	while (++i < g->nlight)
	{
		ft_memcpy(sc->lights[i].pos, &vars->lights[i].position, 12);
		ft_memcpy(sc->lights[i].color, &vars->lights[i].color, 12);
		sc->lights[i].intensity = vars->lights[i].intensity;
		sc->lights[i].is_dir = vars->lights[i].is_dir;
		sc->lights[i].radius = vars->lights[i].radius;
	}
	cl_pack_cam(&sc->cam, vars);
}

static int	upload_to_dev(t_gpu *g, t_gpu_dev *d, t_gpu_scene *sc)
{
	cl_int	err;
	int		no;
	int		nl;

	no = g->nobj;
	if (no == 0)
		no = 1;
	nl = g->nlight;
	if (nl == 0)
		nl = 1;
	d->b_out = clCreateBuffer(d->ctx, CL_MEM_WRITE_ONLY,
			sizeof(float) * WIDTH * d->y_count * 3, NULL, &err);
	d->b_objs = clCreateBuffer(d->ctx,
			CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
			sizeof(t_gpu_obj) * no, sc->objs, &err);
	d->b_lights = clCreateBuffer(d->ctx,
			CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
			sizeof(t_gpu_light) * nl, sc->lights, &err);
	d->b_cam = clCreateBuffer(d->ctx,
			CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
			sizeof(t_gpu_cam), &sc->cam, &err);
	return (d->b_out && d->b_objs && d->b_lights && d->b_cam);
}

int	cl_upload_scene(t_gpu *g, t_vars *vars)
{
	t_gpu_scene	sc;
	int			i;

	if (g->scene_uploaded)
		return (cl_refresh_objects(g, vars));
	cl_upload_tex(g, vars);
	ft_bzero(&sc, sizeof(sc));
	pack_scene(g, vars, &sc);
	i = -1;
	while (++i < g->ndevs)
		if (!upload_to_dev(g, &g->devs[i], &sc))
			return (0);
	g->scene_uploaded = 1;
	return (1);
}
