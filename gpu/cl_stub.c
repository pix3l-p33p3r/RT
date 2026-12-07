/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cl_stub.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:32:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 16:32:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main.h"

int	gpu_init(t_vars *vars)
{
	vars->gpu_ok = 0;
	vars->use_gpu = 0;
	return (0);
}

void	gpu_shutdown(t_vars *vars)
{
	(void)vars;
}

int	gpu_raytrace(t_vars *vars)
{
	(void)vars;
	return (0);
}

void	gpu_reset_camera(t_vars *vars)
{
	(void)vars;
}

void	gpu_sync_motion(t_vars *vars)
{
	(void)vars;
}
