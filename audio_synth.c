/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_synth.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:30:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:30:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static float	note_hz(float base, int semi)
{
	return (base * powf(2.0f, (float)semi / 12.0f));
}

static void	step_update(t_synth *s, int step)
{
	int	bar;
	int	st;

	bar = (step / 16) % 4;
	st = step % 16;
	s->lf = 0.0f;
	if (s->song.lead[st] > AUDIO_REST)
		s->lf = note_hz(s->song.base, s->song.lead[st] + s->song.trans[bar]);
	s->bf = 0.0f;
	if (s->song.bass[st] > AUDIO_REST)
		s->bf = note_hz(s->song.base * 0.5f,
				s->song.bass[st] + s->song.trans[bar]);
}

static float	sample(t_synth *s, float t)
{
	float	v;

	v = 0.0f;
	if (s->lf > 0.0f)
	{
		s->lph += s->lf / (float)AUDIO_RATE;
		s->lph -= floorf(s->lph);
		if (s->lph < s->song.duty)
			v += 0.18f * (1.0f - 0.6f * t);
		else
			v -= 0.18f * (1.0f - 0.6f * t);
	}
	if (s->bf > 0.0f)
	{
		s->bph += s->bf / (float)AUDIO_RATE;
		s->bph -= floorf(s->bph);
		v += 0.22f * (4.0f * fabsf(s->bph - 0.5f) - 1.0f);
	}
	if (((s->song.drum >> (s->cur % 16)) & 1) && t < 0.25f)
	{
		s->lfsr = s->lfsr * 1103515245u + 12345u;
		v += 0.12f * (1.0f - 4.0f * t)
			* (float)((int)((s->lfsr >> 16) & 2) - 1);
	}
	return (v);
}

void	synth_render(t_synth *s, unsigned char *buf, int n)
{
	int		i;
	int		step;
	float	v;

	i = -1;
	while (++i < n)
	{
		step = (int)(s->pos / (unsigned int)s->song.step_len);
		if (step != s->cur)
			step_update(s, step);
		s->cur = step;
		v = sample(s, (float)(s->pos % (unsigned int)s->song.step_len)
				/ (float)s->song.step_len);
		if (s->mute)
			v = 0.0f;
		v = fmaxf(-1.0f, fminf(1.0f, v * 1.4f));
		buf[i] = (unsigned char)(128.0f + v * 110.0f);
		s->pos++;
	}
}

void	synth_init(t_synth *s, const char *scene)
{
	ft_bzero(s, sizeof(*s));
	s->lfsr = 1u;
	s->cur = -1;
	s->fd = -1;
	pick_song(&s->song, scene);
}
