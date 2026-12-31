/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_sphere.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static double	pick_t(double t0, double t1)
{
	if (t0 > EPSILON)
		return (t0);
	if (t1 > EPSILON)
		return (t1);
	return (-1.0);
}

int	hit_sphere(t_ray ray, t_object *obj, t_hit *hit)
{
	t_quad	q;
	t_vec3	oc;
	double	t0;
	double	t1;
	double	radius;

	oc = vec_sub(ray.origin, obj->pos);
	radius = obj->diameter * 0.5;
	q.a = vec_dot(ray.dir, ray.dir);
	q.b = 2.0 * vec_dot(oc, ray.dir);
	q.c = vec_dot(oc, oc) - radius * radius;
	if (!solve_quadratic(q, &t0, &t1))
		return (0);
	hit->t = pick_t(t0, t1);
	if (hit->t < 0.0)
		return (0);
	hit->point = ray_at(ray, hit->t);
	hit->normal = vec_norm(vec_sub(hit->point, obj->pos));
	hit->obj = obj;
	set_face_normal(ray, hit);
	return (1);
}
