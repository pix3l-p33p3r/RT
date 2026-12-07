/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio_song2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:30:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:30:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

void	song_pop(t_song *s)
{
	s->base = 261.63f;
	s->duty = 0.5f;
	s->step_len = AUDIO_RATE * 60 / (150 * 4);
	s->drum = 0x8888 | 0x0202;
	ft_memcpy(s->lead, (int [16]){12, -100, 7, 9, 12, -100, 16, 14, 12, 9,
		7, -100, 9, 7, 4, -100}, sizeof(s->lead));
	ft_memcpy(s->bass, (int [16]){0, -100, 12, -100, 0, -100, 12, -100, 0,
		-100, 12, -100, 7, -100, 12, -100}, sizeof(s->bass));
	ft_memcpy(s->trans, (int [4]){0, 5, 7, 0}, sizeof(s->trans));
}

void	song_techno(t_song *s)
{
	s->base = 220.0f;
	s->duty = 0.25f;
	s->step_len = AUDIO_RATE * 60 / (132 * 4);
	s->drum = 0x5555;
	ft_memcpy(s->lead, (int [16]){12, 12, -100, 15, -100, 12, 19, -100, 12,
		12, -100, 15, 17, 15, 12, -100}, sizeof(s->lead));
	ft_memcpy(s->bass, (int [16]){0, 0, 12, 0, 0, 0, 12, 0, 0, 0, 12, 0, 0,
		0, 10, 12}, sizeof(s->bass));
	ft_memcpy(s->trans, (int [4]){0, 0, -2, -4}, sizeof(s->trans));
}
