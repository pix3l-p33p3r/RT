/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   audio.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 19:30:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 19:30:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"
#include <fcntl.h>
#include <signal.h>
#include <sys/wait.h>
#include <unistd.h>

static void	exec_player(int fd)
{
	int	null_fd;

	unsetenv("LD_PRELOAD");
	dup2(fd, 0);
	close(fd);
	null_fd = open("/dev/null", O_WRONLY);
	if (null_fd >= 0)
	{
		dup2(null_fd, 1);
		dup2(null_fd, 2);
	}
	execlp("aplay", "aplay", "-q", "-t", "raw", "-f", "U8", "-r", "22050",
		"-c", "1", "-", (char *) NULL);
	execlp("paplay", "paplay", "--raw", "--format=u8", "--rate=22050",
		"--channels=1", (char *) NULL);
	execlp("pw-cat", "pw-cat", "--playback", "--format=u8", "--rate=22050",
		"--channels=1", "-", (char *) NULL);
	_exit(0);
}

static int	start_player(t_synth *s, int ctl)
{
	int	out[2];

	if (pipe(out) < 0)
		return (0);
	s->pid = fork();
	if (s->pid == 0)
	{
		close(out[1]);
		close(ctl);
		exec_player(out[0]);
	}
	close(out[0]);
	s->fd = out[1];
	if (s->pid < 0)
		return (close(out[1]), 0);
	fcntl(s->fd, AUDIO_SETPIPE_SZ, 4096);
	return (1);
}

static void	audio_child(int ctl, const char *scene)
{
	t_synth			s;
	unsigned char	buf[AUDIO_CHUNK];
	char			c;
	ssize_t			n;

	synth_init(&s, scene);
	if (!start_player(&s, ctl))
		_exit(0);
	fcntl(ctl, F_SETFL, O_NONBLOCK);
	n = -1;
	while (n != 0)
	{
		n = read(ctl, &c, 1);
		if (n == 1)
			s.mute = !s.mute;
		synth_render(&s, buf, AUDIO_CHUNK);
		if (n != 0 && write(s.fd, buf, AUDIO_CHUNK) < 0)
			n = 0;
	}
	close(s.fd);
	close(ctl);
	waitpid(s.pid, NULL, 0);
	_exit(0);
}

void	audio_start(t_vars *vars, const char *scene)
{
	int		ctl[2];
	char	*env;

	vars->audio_pid = -1;
	vars->audio_ctl = -1;
	if (getenv("RT_MAX_FRAMES") || pipe(ctl) < 0)
		return ;
	signal(SIGPIPE, SIG_IGN);
	vars->audio_pid = fork();
	if (vars->audio_pid == 0)
	{
		close(ctl[1]);
		audio_child(ctl[0], scene);
	}
	close(ctl[0]);
	if (vars->audio_pid < 0)
	{
		close(ctl[1]);
		return ;
	}
	vars->audio_ctl = ctl[1];
	vars->audio_on = 1;
	env = getenv("RT_AUDIO");
	if (env && env[0] == '0' && write(ctl[1], "m", 1) == 1)
		vars->audio_on = 0;
}

void	audio_toggle(t_vars *vars)
{
	if (vars->audio_ctl < 0 || write(vars->audio_ctl, "m", 1) != 1)
	{
		if (vars->audio_ctl > 2)
			close(vars->audio_ctl);
		vars->audio_ctl = -1;
		printf("[rt] Audio: unavailable (no audio player or RT_MAX_FRAMES)\n");
		fflush(stdout);
		return ;
	}
	vars->audio_on = !vars->audio_on;
	if (vars->audio_on)
		printf("[rt] Audio: ON\n");
	else
		printf("[rt] Audio: OFF\n");
	fflush(stdout);
}
