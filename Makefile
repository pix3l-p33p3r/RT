# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/12/27 13:14:37 by elel-yak          #+#    #+#              #
#    Updated: 2026/12/07 16:32:00 by elel-yak         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = rt

CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=gnu11 -Ofast
LDFLAGS = -lmlx -lm -lXext -lX11 -lz
ifeq ($(RT_NIX_OPENCL),1)
CFLAGS += -I/usr/local/include
LDFLAGS += -L/usr/local/lib -lbsd
endif

OCL_CFLAGS = $(CFLAGS) -DCL_TARGET_OPENCL_VERSION=120
OCL_LDFLAGS = $(LDFLAGS) -pthread -lOpenCL
ifneq ($(RT_NIX_OPENCL),1)
OCL_CFLAGS += -I./third_party/OpenCL
OCL_LDFLAGS += -L./third_party/OpenCL/lib -Wl,-rpath,./third_party/OpenCL/lib
endif

COMMON_SRCS = ./parsing/miniRT.c \
		./parsing/check_elements.c \
		./parsing/rt_utils.c \
		./parsing/rt_utils1.c \
		./parsing/get_next_line/get_next_line.c \
		./parsing/get_next_line/get_next_line_utils.c \
		./parsing/check_objects.c \
		./parsing/check_cone.c \
		./parsing/check_extra.c \
		./parsing/check_shapes2.c \
		./parsing/check_bonus_shapes.c \
		./parsing/motion.c \
		./parsing/elements.c \
		./parsing/kepler.c \
		./parsing/myatoi.c \
		vector.c \
		vector1.c \
		vector2.c \
		camera.c \
		Image/image.c \
		Image/image_utils.c \
		Image/filter.c \
		Image/export_ppm.c \
		Transformation/init_matrix.c \
		Transformation/transfor_matrix.c \
		Matrix/init.c \
		Matrix/matrix.c \
		Matrix/inverse.c \
		Matrix/minor.c \
		Matrix/Multiplication.c \
		Objects/Sphere.c \
		Objects/Plane.c \
		raytrace_utils.c \
		raytrace.c \
		Material/material.c \
		Material/Diffuse.c \
		Material/specular.c \
		Material/reflect.c \
		Material/refract.c \
		Material/surface.c \
		Material/ppm.c \
		Material/ppm_sample.c \
		Material/ppm_mip.c \
		Material/stereo.c \
		Objects/Cylinder.c \
		Objects/Cylinder_utils.c \
		Objects/Cone.c \
		Objects/Cone_utils.c \
		Objects/Triangle.c \
		Objects/HalfSphere.c \
		Objects/Disk.c \
		Objects/Paraboloid.c \
		Objects/Torus.c \
		Objects/Csg.c \
		controls.c \
		mouse.c \
		pick.c \
		cleanup.c \
		help.c \
		launcher.c \
		launcher_scan.c \
		launcher_draw.c \
		launcher_ui.c \
		launcher_opt.c \
		audio.c \
		audio_synth.c \
		audio_song.c \
		audio_song2.c \
		hud.c \
		hud_sys.c \
		main.c

CPU_SRCS = $(COMMON_SRCS) \
		Parallel/single.c \
		gpu/cl_stub.c

MT_SRCS = $(COMMON_SRCS) \
		Parallel/threads.c \
		gpu/cl_stub.c

OCL_SRCS = $(COMMON_SRCS) \
		Parallel/threads.c \
		gpu/cl_init.c \
		gpu/cl_setup.c \
		gpu/cl_scene.c \
		gpu/cl_camera.c \
		gpu/cl_render.c \
		gpu/cl_motion.c \
		gpu/cl_tex.c

OBJS = $(CPU_SRCS:.c=.o)
MT_OBJS = $(MT_SRCS:.c=.o)
OCL_OBJS = $(OCL_SRCS:.c=.o)

all : $(NAME)

HEADERS = main.h parsing/miniRT.h parsing/get_next_line/get_next_line.h \
	libft/libft.h gpu/cl_internal.h

%.o : %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME) : $(OBJS)
	$(MAKE) -C ./libft -j4
	$(CC) $(CFLAGS) $(OBJS) ./libft/libft.a $(LDFLAGS) -o $(NAME)

mt : rt-mt

rt-mt : $(MT_OBJS)
	$(MAKE) -C ./libft -j4
	$(CC) $(CFLAGS) $(MT_OBJS) ./libft/libft.a $(LDFLAGS) -pthread -o rt-mt

ocl : rt-ocl

rt-ocl :
ifeq ($(RT_NIX_OPENCL),1)
	$(MAKE) clean
	$(MAKE) -C ./libft fclean
	$(MAKE) CFLAGS="$(OCL_CFLAGS)" $(OCL_OBJS)
	$(MAKE) -C ./libft -j4
	$(CC) $(OCL_CFLAGS) $(OCL_OBJS) ./libft/libft.a $(OCL_LDFLAGS) -o rt-ocl
	$(MAKE) clean
	$(MAKE) -C ./libft fclean
else
	"$$HOME/.local/bin/nix-enter" bash -lc 'cd "$(CURDIR)" && nix develop --command $(MAKE) rt-ocl'
endif

gpu : rt-ocl rt-gpu

rt-gpu :
	@printf '%s\n' \
		'#!/usr/bin/env bash' \
		'set -euo pipefail' \
		'DIR="$$(cd "$$(dirname "$$0")" && pwd)"' \
		'exec "$$HOME/.local/bin/nix-enter" bash -lc "' \
		'  cd $$(printf '\''%q'\'' "$$DIR")' \
		'  exec nix develop --command bash -lc '\''if [ ! -x ./rt-ocl ]; then make ocl >/dev/null; fi; exec env LD_PRELOAD=\"\$$RT_LIBSTDCXX\$${LD_PRELOAD:+:\$$LD_PRELOAD}\" RT_USE_GPU=1 ./rt-ocl \"\$$@\"'\'' -- $$(printf '\''%q '\'' "$$@")' \
		'"' > rt-gpu
	@chmod +x rt-gpu

HD_DIR ?= $(if $(wildcard /goinfre/$(USER)),/goinfre/$(USER),$(HOME)/.cache)/rt-assets
HD_URL = https://www.solarsystemscope.com/textures/download
HD_MAPS = sun:sun:4096 mercury:mercury:4096 venus_atmosphere:venus:4096 \
	earth_daymap:earth:4096 moon:moon:4096 mars:mars:4096 \
	jupiter:jupiter:4096 saturn:saturn:4096 uranus:uranus:4096 \
	neptune:neptune:4096 stars_milky_way:milky_way:8192
MAGICK := $(shell command -v magick 2>/dev/null || echo convert)

hd :
	@mkdir -p $(HD_DIR)
	@for m in $(HD_MAPS); do \
		src=$${m%%:*}; rest=$${m#*:}; dst=$${rest%%:*}; w=$${rest##*:}; \
		if [ ! -f "$(HD_DIR)/$$dst.ppm" ]; then \
			echo "[hd] $$dst ($${w}px)"; \
			for r in 8k 4k 2k; do \
				curl -sfL -A "Mozilla/5.0" -o "$(HD_DIR)/$$src.jpg" \
					"$(HD_URL)/$${r}_$$src.jpg" && break; \
			done; \
			$(MAGICK) "$(HD_DIR)/$$src.jpg" -resize "$${w}x>" -depth 8 \
				-strip "ppm:$(HD_DIR)/$$dst.ppm" || exit 1; \
			rm -f "$(HD_DIR)/$$src.jpg"; \
		fi; \
	done
	@ln -sfn $(HD_DIR) assets/hd
	@echo "[hd] ready: ./rt-mt scenes/solar_system_hd.rt"

clean :
	$(MAKE) clean -C ./libft
	rm -rf $(OBJS) $(MT_OBJS) $(OCL_OBJS)

fclean : clean
	$(MAKE) fclean -C ./libft
	rm -rf $(NAME) rt-mt rt-ocl rt_ocl rt-gpu

re : fclean all

build :
	$(MAKE) mt
	$(MAKE) gpu
	$(MAKE) hd
	$(MAKE) all
	$(MAKE) clean

.PHONY : all clean fclean re build mt ocl gpu rt-ocl hd
