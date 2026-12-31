/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	setup_camera(t_camera *cam, int width, int height)
{
	t_vec3	world_up;
	double	aspect;

	cam->width = width;
	cam->height = height;
	cam->forward = vec_norm(cam->dir);
	world_up = vec3(0.0, 1.0, 0.0);
	if (fabs(vec_dot(cam->forward, world_up)) > 0.999)
		world_up = vec3(0.0, 0.0, 1.0);
	cam->right = vec_norm(vec_cross(world_up, cam->forward));
	cam->up = vec_norm(vec_cross(cam->forward, cam->right));
	aspect = (double)width / (double)height;
	cam->half_w = tan(deg_to_rad(cam->fov) * 0.5);
	cam->half_h = cam->half_w / aspect;
}

t_ray	camera_ray(t_camera *cam, int x, int y)
{
	t_ray	ray;
	double	px;
	double	py;
	t_vec3	dir;

	px = (2.0 * ((x + 0.5) / cam->width) - 1.0) * cam->half_w;
	py = (1.0 - 2.0 * ((y + 0.5) / cam->height)) * cam->half_h;
	dir = vec_add(cam->forward, vec_add(vec_scale(cam->right, px),
				vec_scale(cam->up, py)));
	ray.origin = cam->pos;
	ray.dir = vec_norm(dir);
	return (ray);
}
