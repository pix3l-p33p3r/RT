/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   filter.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:54:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 16:54:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main.h"

static t_vector	filter_sepia(t_vector c)
{
	t_vector	o;

	o.x = 0.393f * c.x + 0.769f * c.y + 0.189f * c.z;
	o.y = 0.349f * c.x + 0.686f * c.y + 0.168f * c.z;
	o.z = 0.272f * c.x + 0.534f * c.y + 0.131f * c.z;
	return (o);
}

static t_vector	filter_cartoon(t_vector c)
{
	t_vector	o;

	o.x = floorf(fminf(c.x, 1.0f) * 4.0f) / 4.0f;
	o.y = floorf(fminf(c.y, 1.0f) * 4.0f) / 4.0f;
	o.z = floorf(fminf(c.z, 1.0f) * 4.0f) / 4.0f;
	return (o);
}

t_vector	apply_filter(int mode, t_vector c)
{
	float	l;

	if (mode == 1)
		return (filter_sepia(c));
	if (mode == 2)
	{
		l = 0.299f * c.x + 0.587f * c.y + 0.114f * c.z;
		return (new_vec(l, l, l));
	}
	if (mode == 3)
		return (filter_cartoon(c));
	return (c);
}

void	cycle_filter(t_vars *vars)
{
	const char	*names[4];

	names[0] = "OFF";
	names[1] = "Sepia";
	names[2] = "Grayscale";
	names[3] = "Cartoon";
	vars->filter_mode = (vars->filter_mode + 1) % 4;
	printf("[rt] Filter: %s\n", names[vars->filter_mode]);
	fflush(stdout);
	render(vars);
}
