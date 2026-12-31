/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shade.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_color	ambient_term(t_scene *scene, t_color obj_color)
{
	return (color_scale(color_mul(scene->ambient_color, obj_color),
			scene->ambient_ratio));
}

static t_color	diffuse_term(t_hit *hit, t_light *light, t_color obj_color)
{
	t_vec3	l;
	double	ndotl;
	t_color	diff;

	l = vec_norm(vec_sub(light->pos, hit->point));
	ndotl = vec_dot(hit->normal, l);
	if (ndotl < 0.0)
		ndotl = 0.0;
	diff = color_mul(light->color, obj_color);
	return (color_scale(diff, light->brightness * ndotl));
}

t_color	shade_hit(t_scene *scene, t_ray ray, t_hit *hit)
{
	t_color	obj_color;
	t_color	result;
	t_light	*light;

	(void)ray;
	obj_color = hit->obj->color;
	result = ambient_term(scene, obj_color);
	light = &scene->lights[0];
	if (!in_shadow(scene, hit, light))
		result = color_add(result, diffuse_term(hit, light, obj_color));
	return (color_clamp(result));
}
