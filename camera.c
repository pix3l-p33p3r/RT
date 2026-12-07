/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/08 06:34:40 by elel-yak          #+#    #+#             */
/*   Updated: 2023/12/26 19:55:16 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "main.h"

t_ray	new_ray(t_vector point1, t_vector point2)
{
	t_ray	ray;

	ray.point1 = point1;
	ray.point2 = point2;
	ray.direction = sub_vec(point2, point1);
	return (ray);
}

t_ray	generate_ray(float x, float y, t_camera *camera)
{
	t_vector	part1;
	t_vector	part2;

	part1 = add_vec(camera->screen_center, scale_vec(camera->screen_u, x));
	part2 = add_vec(part1, scale_vec(camera->screen_v, y));
	return (new_ray(camera->origin, part2));
}

void	rebuild_camera(t_camera *cam)
{
	t_vector	up;

	cam->up_vector = new_vec(0.0f, 0.0f, 1.0f);
	cam->cam_w = normalized(cam->cam_w);
	up = cam->up_vector;
	if (fabsf(cam->cam_w.z) > 0.999f)
		up = new_vec(0.0f, 1.0f, 0.0f);
	cam->cam_u = normalized(cross_product(cam->cam_w, up));
	cam->cam_v = normalized(cross_product(cam->cam_u, cam->cam_w));
	cam->lookat = add_vec(cam->origin, cam->cam_w);
	cam->screen_center = add_vec(cam->origin,
			scale_vec(cam->cam_w, cam->focal_length));
	cam->screen_u = scale_vec(cam->cam_u, cam->horizontal);
	cam->screen_v = scale_vec(cam->cam_v, cam->horizontal / cam->aspect_ratio);
}
