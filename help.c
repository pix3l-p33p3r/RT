/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   help.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:55:00 by elel-yak          #+#    #+#             */
/*   Updated: 2026/12/07 18:55:00 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

static void	print_controls(void)
{
	printf("Keyboard:\n"
		"  W / S            Move camera forward / backward\n"
		"  A / D            Move camera left / right\n"
		"  Q / E            Move camera up / down\n"
		"  Arrow keys       Rotate camera (yaw / pitch)\n"
		"  K                Toggle stats HUD (FPS, ms, CPU/GPU %%, temp)\n"
		"  F                Cycle filter: off, sepia, grayscale, cartoon\n"
		"  Space            Pause / resume animation\n"
		"  + / -            Animation faster / slower (1x..16x)\n"
		"  V                Cycle stereo: mono, red-cyan anaglyph, VR SBS\n"
		"  G                Switch GPU (OpenCL) / CPU renderer\n"
		"  M                Toggle the scene's 8-bit music on / off\n"
		"  P                Save current frame to render_out.ppm\n"
		"  ESC / X          Exit and free everything\n\n"
		"Mouse:\n"
		"  Left-drag        Look around with the camera\n"
		"  Right-drag       Move a shape across its plane\n"
		"                   (orbiting planets take the new orbit radius)\n\n");
}

static void	print_env(void)
{
	printf("Environment variables:\n"
		"  RT_THREADS=N     Worker threads for ./rt-mt (default: all cores)\n"
		"  RT_STEREO=0|1|2  Start in mono, anaglyph or side-by-side VR\n"
		"  RT_FILTER=0..3   Start with filter: off, sepia, gray, cartoon\n"
		"  RT_HUD=1         Start with the stats HUD visible\n"
		"  RT_AUDIO=0       Start with music off (M turns it on)\n"
		"  RT_USE_GPU=1     Render on the GPU (set by ./rt-gpu)\n"
		"  RT_HYBRID=1      GPU+MT: GPUs and CPU threads share each frame\n"
		"  RT_MAX_FRAMES=N  Stop after N frames and exit cleanly\n"
		"  RT_EXPORT_PATH=f Save the last frame to PPM file f\n\n");
}

static void	print_build(void)
{
	printf("Build targets:\n"
		"  make             ./rt      single-threaded CPU\n"
		"  make mt          ./rt-mt   multi-threaded CPU\n"
		"  make ocl         ./rt-ocl  OpenCL + threads (Nix devShell)\n"
		"  make gpu         ./rt-gpu  dual-GPU launcher (builds rt-ocl)\n"
		"  make hd          4k planets + 8k sky into assets/hd\n"
		"  make build       rt + mt + ocl + gpu + hd, then clean\n"
		"  make clean | fclean | re\n");
}

int	print_rt_help(void)
{
	printf("Usage: ./rt <scene.rt>   (same for ./rt-mt and ./rt-gpu)\n"
		"       ./rt               launcher window: mode, options, scene\n"
		"       ./rt -h | --help\n\n");
	print_controls();
	print_env();
	print_build();
	return (0);
}
