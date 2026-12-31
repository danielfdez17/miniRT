/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_plane.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	hit_plane(t_ray ray, t_object *obj, t_hit *hit)
{
	double	denom;
	double	t;

	denom = vec_dot(ray.dir, obj->dir);
	if (fabs(denom) < EPSILON)
		return (0);
	t = vec_dot(vec_sub(obj->pos, ray.origin), obj->dir) / denom;
	if (t <= EPSILON)
		return (0);
	hit->t = t;
	hit->point = ray_at(ray, t);
	hit->normal = obj->dir;
	hit->obj = obj;
	set_face_normal(ray, hit);
	return (1);
}
