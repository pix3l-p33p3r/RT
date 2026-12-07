/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   single.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:32:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 16:32:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main.h"

int	rt_thread_count(void)
{
	return (1);
}

void	threaded_raytrace(t_vars *vars)
{
	t_thr_arg	arg;

	vars->frames++;
	arg.vars = vars;
	arg.y0 = 0;
	arg.y1 = HEIGHT;
	arg.xfact = 1.0f / ((float)WIDTH / 2.0f);
	arg.yfact = 1.0f / ((float)HEIGHT / 2.0f);
	arg.rng = (unsigned int)(vars->frames * 747796405u);
	raytrace_rows(&arg);
}
