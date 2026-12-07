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

t_parse_ctx	*parse_ctx(void)
{
	static t_parse_ctx	ctx;

	return (&ctx);
}

void	parse_exit(void)
{
	t_parse_ctx	*ctx;

	ctx = parse_ctx();
	free(ctx->line);
	ctx->line = NULL;
	if (ctx->fd >= 0)
		close(ctx->fd);
	ctx->fd = -1;
	get_next_line(-1);
	free_ppm(ctx->tex);
	ctx->tex = NULL;
	if (ctx->vars)
		cleanup_vars(ctx->vars);
	ctx->vars = NULL;
	exit(EXIT_FAILURE);
}
