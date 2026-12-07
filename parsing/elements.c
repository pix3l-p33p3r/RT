/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   elements.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 22:40:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/11/24 22:40:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "miniRT.h"

static int	read_f(char *line, int *i, float *dst, float lim)
{
	*i = skip_space(line, *i);
	if (!line[*i])
		return (0);
	*dst = parse_number(line, i);
	check_numbers(*dst, -lim, lim);
	return (1);
}

void	parse_orbit(t_object *obj, char *line, int *i)
{
	if (!read_f(line, i, &obj->orbit, 3.0f))
		return ;
	if (!read_f(line, i, &obj->incl, 1.6f))
		return ;
	if (!read_f(line, i, &obj->drift, 0.2f))
		return ;
	if (!read_f(line, i, &obj->ecc, 0.9f))
		return ;
	if (!read_f(line, i, &obj->node, 7.0f))
		return ;
	if (!read_f(line, i, &obj->peri, 7.0f))
		return ;
	if (!read_f(line, i, &obj->phase, 7.0f))
		return ;
	if (!read_f(line, i, &obj->axis, 40.0f))
		return ;
	*i = skip_space(line, *i);
	if (line[*i])
		unexpected_error(line, *i);
}
