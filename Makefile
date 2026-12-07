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
		cleanup.c \
		hud.c \
		hud_sys.c \
		main.c

CPU_SRCS = $(COMMON_SRCS) \
		Parallel/single.c \
		gpu/cl_stub.c

OCL_SRCS = $(COMMON_SRCS) \
		Parallel/threads.c \
		gpu/cl_init.c \
		gpu/cl_setup.c \
		gpu/cl_scene.c \
		gpu/cl_camera.c \
		gpu/cl_render.c \
		gpu/cl_motion.c

OBJS = $(CPU_SRCS:.c=.o)
OCL_OBJS = $(OCL_SRCS:.c=.o)

all : $(NAME)

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME) : $(OBJS)
	$(MAKE) -C ./libft -j4
	$(CC) $(CFLAGS) $(OBJS) ./libft/libft.a $(LDFLAGS) -o $(NAME)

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

clean :
	$(MAKE) clean -C ./libft
	rm -rf $(OBJS) $(OCL_OBJS)

fclean : clean
	$(MAKE) fclean -C ./libft
	rm -rf $(NAME) rt-ocl rt_ocl rt-gpu

re : fclean all

.PHONY : all clean fclean re ocl gpu rt-ocl
