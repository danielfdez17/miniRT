/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_color	trace_ray(t_scene *scene, t_ray ray)
{
	t_hit	hit;

	if (closest_hit(scene, ray, &hit))
		return (shade_hit(scene, ray, &hit));
	return (vec3(0.0, 0.0, 0.0));
}

void	render_scene(t_scene *scene, mlx_image_t *img)
{
	int		x;
	int		y;
	t_ray	ray;
	t_color	color;

	setup_camera(&scene->camera, img->width, img->height);
	y = 0;
	while (y < (int)img->height)
	{
		x = 0;
		while (x < (int)img->width)
		{
			ray = camera_ray(&scene->camera, x, y);
			color = trace_ray(scene, ray);
			mlx_put_pixel(img, x, y, color_to_rgba(color));
			x++;
		}
		y++;
	}
}
