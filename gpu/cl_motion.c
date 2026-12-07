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

int	cl_cpu_share(t_gpu *g)
{
	int		total_cu;
	int		cpu_w;
	char	*env;
	int		i;

	total_cu = 0;
	i = -1;
	while (++i < g->ndevs)
		total_cu += (int)g->devs[i].cu;
	if (total_cu == 0)
		total_cu = g->ndevs;
	g->cpu_rows = 0;
	env = getenv("RT_HYBRID");
	if (!env || strcmp(env, "1") != 0)
		return (total_cu);
	cpu_w = rt_thread_count() / 8;
	if (cpu_w < 1)
		cpu_w = 1;
	g->cpu_rows = (int)((long)HEIGHT * cpu_w / (total_cu + cpu_w));
	return (total_cu);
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
