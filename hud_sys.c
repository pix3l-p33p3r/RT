/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_sys.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 14:52:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 14:52:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

double	hud_now_sec(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return ((double)ts.tv_sec + (double)ts.tv_nsec * 1e-9);
}

static int	read_cpu_pct(t_hud *h)
{
	FILE				*f;
	unsigned long long	v[7];
	unsigned long long	tot;
	unsigned long long	idl;
	int					pct;

	f = fopen("/proc/stat", "r");
	if (!f)
		return (-1);
	pct = fscanf(f, "cpu %llu %llu %llu %llu %llu %llu %llu",
			&v[0], &v[1], &v[2], &v[3], &v[4], &v[5], &v[6]);
	fclose(f);
	if (pct != 7)
		return (-1);
	tot = v[0] + v[1] + v[2] + v[3] + v[4] + v[5] + v[6];
	idl = v[3] + v[4];
	pct = -1;
	if (h->cpu_tot > 0 && tot > h->cpu_tot)
		pct = (int)(100ULL * ((tot - h->cpu_tot) - (idl - h->cpu_idl))
				/ (tot - h->cpu_tot));
	h->cpu_tot = tot;
	h->cpu_idl = idl;
	return (pct);
}

static int	read_temp_c(void)
{
	char	path[64];
	FILE	*f;
	int		i;
	int		val;

	i = 0;
	while (i < 10)
	{
		snprintf(path, sizeof(path),
			"/sys/class/thermal/thermal_zone%d/temp", i);
		f = fopen(path, "r");
		if (f)
		{
			if (fscanf(f, "%d", &val) == 1 && val > 0)
			{
				fclose(f);
				return (val / 1000);
			}
			fclose(f);
		}
		i++;
	}
	return (-1);
}

static int	read_gpu_pct(void)
{
	char	path[64];
	FILE	*f;
	int		i;
	int		val;

	i = 0;
	while (i < 4)
	{
		snprintf(path, sizeof(path),
			"/sys/class/drm/card%d/device/gpu_busy_percent", i);
		f = fopen(path, "r");
		if (f)
		{
			if (fscanf(f, "%d", &val) == 1 && val >= 0 && val <= 100)
			{
				fclose(f);
				return (val);
			}
			fclose(f);
		}
		i++;
	}
	return (-1);
}

void	hud_poll_sys(t_hud *h)
{
	double	now;

	now = hud_now_sec();
	if (h->last_poll > 0.0 && now - h->last_poll < 0.5)
		return ;
	h->last_poll = now;
	h->cpu_pct = read_cpu_pct(h);
	h->gpu_pct = read_gpu_pct();
	h->temp_c = read_temp_c();
}
