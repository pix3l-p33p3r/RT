/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cl_motion.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 22:20:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/11/24 22:20:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cl_internal.h"

int	cl_refresh_objects(t_gpu *g, t_vars *vars)
{
	t_gpu_scene	sc;
	int			i;
	int			n;

	ft_bzero(&sc, sizeof(sc));
	pack_scene(g, vars, &sc);
	n = g->nobj;
	if (n < 1)
		return (1);
	i = 0;
	while (i < g->ndevs)
	{
		if (g->devs[i].b_objs)
			clEnqueueWriteBuffer(g->devs[i].queue, g->devs[i].b_objs,
				CL_TRUE, 0, sizeof(t_gpu_obj) * (size_t)n, sc.objs,
				0, NULL, NULL);
		i++;
	}
	return (1);
}

void	gpu_sync_motion(t_vars *vars)
{
	t_gpu	*g;

	if (!vars->gpu_ok || !vars->gpu)
		return ;
	g = (t_gpu *)vars->gpu;
	if (!g->scene_uploaded)
		return ;
	cl_refresh_objects(g, vars);
}
