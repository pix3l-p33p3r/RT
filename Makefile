# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2023/12/27 13:14:37 by elel-yak          #+#    #+#              #
#    Updated: 2023/12/27 16:12:53 by elel-yak         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = rt

CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=gnu11 -DCL_TARGET_OPENCL_VERSION=120
CFLAGS += -Ofast
# CFLAGS += -fsanitize=address -fsanitize=leak -g3 
LDFLAGS = -lmlx -lm -lXext -lX11 -lz -pthread -lOpenCL
ifeq ($(RT_NIX_OPENCL),1)
CFLAGS += -I/usr/local/include
LDFLAGS += -L/usr/local/lib -lbsd
else
LDFLAGS += -L./third_party/OpenCL/lib -Wl,-rpath,./third_party/OpenCL/lib
CFLAGS += -I./third_party/OpenCL
endif

SRCS = 	./parsing/miniRT.c\
	  	./parsing/check_elements.c\
	  	./parsing/rt_utils.c\
	  	./parsing/rt_utils1.c\
	  	./parsing/get_next_line/get_next_line.c\
	  	./parsing/get_next_line/get_next_line_utils.c\
		./parsing/check_objects.c\
		./parsing/check_cone.c\
		./parsing/check_extra.c\
		./parsing/check_shapes2.c\
		./parsing/check_bonus_shapes.c\
		./parsing/motion.c\
		./parsing/elements.c\
		./parsing/kepler.c\
		./parsing/myatoi.c\
		vector.c \
		vector1.c \
		vector2.c \
		camera.c \
		Image/image.c \
		Image/image_utils.c \
		Image/export_ppm.c \
		Transformation/init_matrix.c \
		Transformation/transfor_matrix.c\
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
		Parallel/threads.c \
		gpu/cl_init.c \
		gpu/cl_setup.c \
		gpu/cl_scene.c \
		gpu/cl_camera.c \
		gpu/cl_render.c \
		gpu/cl_motion.c \
		controls.c \
		cleanup.c \
		hud.c \
		hud_sys.c \
		main.c

OBJS = $(SRCS:.c=.o)

all : $(NAME)

%.o : %.c
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME) : $(OBJS)
	make -C ./libft -j4
	$(CC) $(CFLAGS) $(OBJS) ./libft/libft.a $(LDFLAGS) -o $(NAME)

rt-ocl :
ifeq ($(RT_NIX_OPENCL),1)
	$(MAKE) clean
	$(MAKE) -C ./libft fclean
	$(MAKE) $(OBJS)
	$(MAKE) -C ./libft -j4
	$(CC) $(CFLAGS) $(OBJS) ./libft/libft.a $(LDFLAGS) -o rt-ocl
	$(MAKE) clean
	$(MAKE) -C ./libft fclean
else
	"$$HOME/.local/bin/nix-enter" bash -lc 'cd "$(CURDIR)" && nix develop --command $(MAKE) rt-ocl'
endif

gpu : rt-ocl
	chmod +x rt-gpu

clean :
	make clean -C ./libft
	rm -rf $(OBJS)

fclean : clean
	make fclean -C ./libft
	rm -rf $(NAME) rt-ocl rt_ocl

re : fclean all

.PHONY : all clean fclean re gpu rt-ocl
