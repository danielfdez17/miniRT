/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shade_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_color	diff_one(t_hit *hit, t_light *light, t_color obj_color)
{
	t_vec3	l;
	double	ndotl;

	l = vec_norm(vec_sub(light->pos, hit->point));
	ndotl = vec_dot(hit->normal, l);
	if (ndotl < 0.0)
		ndotl = 0.0;
	return (color_scale(color_mul(light->color, obj_color),
			light->brightness * ndotl));
}

static t_color	spec_one(t_ray ray, t_hit *hit, t_light *light)
{
	t_vec3	l;
	t_vec3	v;
	t_vec3	r;
	double	rv;
	double	s;

	l = vec_norm(vec_sub(light->pos, hit->point));
	v = vec_norm(vec_neg(ray.dir));
	r = vec_reflect(vec_neg(l), hit->normal);
	rv = vec_dot(r, v);
	if (rv < 0.0)
		rv = 0.0;
	s = pow(rv, 64.0) * light->brightness * 0.6;
	return (color_scale(light->color, s));
}

t_color	shade_hit(t_scene *scene, t_ray ray, t_hit *hit)
{
	t_color	result;
	t_color	obj_color;
	t_light	*light;
	int		i;

	apply_bump(hit);
	obj_color = object_color(hit);
	result = color_scale(color_mul(scene->ambient_color, obj_color),
			scene->ambient_ratio);
	i = 0;
	while (i < scene->light_count)
	{
		light = &scene->lights[i];
		if (!in_shadow(scene, hit, light))
		{
			result = color_add(result, diff_one(hit, light, obj_color));
			if (hit->obj->mat.shine)
				result = color_add(result, spec_one(ray, hit, light));
		}
		i++;
	}
	return (color_clamp(result));
}
