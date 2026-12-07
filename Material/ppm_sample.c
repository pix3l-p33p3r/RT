/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ppm_sample.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 17:40:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 17:55:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../main.h"

static t_vector	texel(t_ppm *p, int x, int y)
{
	unsigned char	*px;
	size_t			idx;
	int				w;
	int				h;

	w = p->lw[p->lod];
	h = p->lh[p->lod];
	x = ((x % w) + w) % w;
	if (y < 0)
		y = 0;
	if (y >= h)
		y = h - 1;
	px = p->lev[p->lod];
	idx = ((size_t)y * (size_t)w + (size_t)x) * 3;
	return (new_vec((float)px[idx] / 255.0f,
			(float)px[idx + 1] / 255.0f,
			(float)px[idx + 2] / 255.0f));
}

static t_vector	lerp_vec(t_vector a, t_vector b, float t)
{
	return (add_vec(scale_vec(a, 1.0f - t), scale_vec(b, t)));
}

t_vector	sample_ppm(t_ppm *ppm, float u, float v)
{
	float		fx;
	float		fy;
	int			x;
	int			y;
	t_vector	top;

	if (!ppm || !ppm->rgb || ppm->nlev <= 0 || ppm->lod >= ppm->nlev)
		return (new_vec(1.0f, 0.0f, 1.0f));
	fx = (u - floorf(u)) * (float)ppm->lw[ppm->lod] - 0.5f;
	fy = (v - floorf(v)) * (float)ppm->lh[ppm->lod] - 0.5f;
	x = (int)floorf(fx);
	y = (int)floorf(fy);
	fx -= (float)x;
	fy -= (float)y;
	top = lerp_vec(texel(ppm, x, y), texel(ppm, x + 1, y), fx);
	return (lerp_vec(top, lerp_vec(texel(ppm, x, y + 1),
				texel(ppm, x + 1, y + 1), fx), fy));
}
