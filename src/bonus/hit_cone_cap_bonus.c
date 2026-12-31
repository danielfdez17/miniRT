/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_cone_cap_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3	cone_normal(t_object *obj, t_vec3 point)
{
	t_vec3	apex;
	t_vec3	axis;
	t_vec3	w;
	double	k;
	double	m;

	apex = vec_add(obj->pos, vec_scale(obj->dir, obj->height * 0.5));
	axis = vec_neg(obj->dir);
	w = vec_sub(point, apex);
	k = (obj->diameter * 0.5) / obj->height;
	m = vec_dot(w, axis);
	return (vec_norm(vec_sub(w, vec_scale(axis, (1.0 + k * k) * m))));
}

int	hit_cone_cap(t_ray ray, t_object *obj, t_hit *hit)
{
	t_object	plane;
	t_vec3		base;
	t_vec3		v;
	double		radius;

	base = vec_sub(obj->pos, vec_scale(obj->dir, obj->height * 0.5));
	plane = *obj;
	plane.pos = base;
	if (!hit_plane(ray, &plane, hit))
		return (0);
	radius = obj->diameter * 0.5;
	v = vec_sub(hit->point, base);
	if (vec_dot(v, v) > radius * radius)
		return (0);
	hit->obj = obj;
	return (1);
}
