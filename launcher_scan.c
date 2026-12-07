/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   launcher_scan.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:00:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:00:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <dirent.h>

static int	is_scene(const char *name)
{
	size_t	len;

	len = ft_strlen(name);
	return (len > 3 && ft_strncmp(name + len - 3, ".rt", 4) == 0);
}

static void	sort_scenes(t_launch *l)
{
	int		i;
	int		j;
	char	*tmp;

	i = 0;
	while (++i < l->nscene)
	{
		j = i;
		while (j > 0 && ft_strncmp(l->scenes[j - 1], l->scenes[j], 256) > 0)
		{
			tmp = l->scenes[j];
			l->scenes[j] = l->scenes[j - 1];
			l->scenes[j - 1] = tmp;
			j--;
		}
	}
}

int	launcher_scan(t_launch *l)
{
	DIR				*dir;
	struct dirent	*ent;

	l->nscene = 0;
	dir = opendir("scenes");
	if (!dir)
		return (0);
	ent = readdir(dir);
	while (ent && l->nscene < LAUNCH_MAX)
	{
		if (is_scene(ent->d_name))
		{
			l->scenes[l->nscene] = ft_strdup(ent->d_name);
			if (l->scenes[l->nscene])
				l->nscene++;
		}
		ent = readdir(dir);
	}
	closedir(dir);
	sort_scenes(l);
	return (l->nscene);
}

void	launcher_free(t_launch *l)
{
	while (l->nscene > 0)
		free(l->scenes[--l->nscene]);
	if (l->mlx && l->img.img)
		mlx_destroy_image(l->mlx, l->img.img);
	if (l->mlx && l->win)
		mlx_destroy_window(l->mlx, l->win);
	if (l->mlx)
	{
		mlx_destroy_display(l->mlx);
		free(l->mlx);
	}
	l->img.img = NULL;
	l->win = NULL;
	l->mlx = NULL;
}
