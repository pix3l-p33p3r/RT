/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_song.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:30:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:30:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <string.h>

static void	song_space(t_song *s)
{
	s->base = 220.0f;
	s->duty = 0.5f;
	s->step_len = AUDIO_RATE * 60 / (84 * 4);
	s->drum = 0x0101;
	ft_memcpy(s->lead, (int [16]){0, -100, 7, -100, 12, -100, 7, -100, 3,
		-100, 7, -100, 15, -100, 12, -100}, sizeof(s->lead));
	ft_memcpy(s->bass, (int [16]){0, -100, -100, -100, 0, -100, -100, -100,
		0, -100, -100, -100, 7, -100, -100, -100}, sizeof(s->bass));
	ft_memcpy(s->trans, (int [4]){0, -4, -2, -5}, sizeof(s->trans));
}

static void	song_crystal(t_song *s)
{
	s->base = 523.25f;
	s->duty = 0.125f;
	s->step_len = AUDIO_RATE * 60 / (128 * 4);
	s->drum = 0x2222;
	ft_memcpy(s->lead, (int [16]){0, 4, 7, 11, 12, 11, 7, 4, 0, 4, 7, 12,
		16, 12, 7, 4}, sizeof(s->lead));
	ft_memcpy(s->bass, (int [16]){0, -100, 0, -100, 7, -100, 7, -100, 0,
		-100, 0, -100, 7, -100, 12, -100}, sizeof(s->bass));
	ft_memcpy(s->trans, (int [4]){0, 5, -3, -5}, sizeof(s->trans));
}

static void	song_desert(t_song *s)
{
	s->base = 220.0f;
	s->duty = 0.25f;
	s->step_len = AUDIO_RATE * 60 / (100 * 4);
	s->drum = 0x1111 | 0x0404;
	ft_memcpy(s->lead, (int [16]){0, 1, 4, 1, 5, 4, 1, 0, 7, 8, 7, 5, 4, 1,
		0, -100}, sizeof(s->lead));
	ft_memcpy(s->bass, (int [16]){0, -100, -100, -100, -100, -100, 0, -100,
		0, -100, -100, -100, 1, -100, 0, -100}, sizeof(s->bass));
	ft_memcpy(s->trans, (int [4]){0, 0, 5, 0}, sizeof(s->trans));
}

static void	song_default(t_song *s)
{
	s->base = 261.63f;
	s->duty = 0.5f;
	s->step_len = AUDIO_RATE * 60 / (110 * 4);
	s->drum = 0x0101 | 0x1010;
	ft_memcpy(s->lead, (int [16]){0, -100, 4, -100, 7, -100, 4, -100, 9,
		-100, 7, -100, 4, -100, 2, -100}, sizeof(s->lead));
	ft_memcpy(s->bass, (int [16]){0, -100, -100, -100, 7, -100, -100, -100,
		0, -100, -100, -100, 7, -100, 5, -100}, sizeof(s->bass));
	ft_memcpy(s->trans, (int [4]){0, -3, 5, 7}, sizeof(s->trans));
}

void	pick_song(t_song *s, const char *n)
{
	if (strstr(n, "solar") || strstr(n, "orbit") || strstr(n, "milkyway"))
		song_space(s);
	else if (strstr(n, "glass") || strstr(n, "prism") || strstr(n, "mirror")
		|| strstr(n, "liquid") || strstr(n, "stereo"))
		song_crystal(s);
	else if (strstr(n, "giza"))
		song_desert(s);
	else if (strstr(n, "pokeball") || strstr(n, "multi_spots"))
		song_pop(s);
	else if (strstr(n, "logo") || strstr(n, "secret") || strstr(n, "csg"))
		song_techno(s);
	else
		song_default(s);
}
