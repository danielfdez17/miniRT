/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_cone_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_vec3	cone_apex(t_object *obj)
{
	return (vec_add(obj->pos, vec_scale(obj->dir, obj->height * 0.5)));
}

static void	cone_quad(t_ray ray, t_object *obj, t_quad *q)
{
	t_vec3	axis;
	t_vec3	oc;
	double	dv;
	double	ov;
	double	k;

	axis = vec_neg(obj->dir);
	oc = vec_sub(ray.origin, cone_apex(obj));
	dv = vec_dot(ray.dir, axis);
	ov = vec_dot(oc, axis);
	k = (obj->diameter * 0.5) / obj->height;
	q->a = vec_len_sq(vec_sub(ray.dir, vec_scale(axis, dv)));
	q->a -= k * k * dv * dv;
	q->b = vec_dot(vec_sub(oc, vec_scale(axis, ov)),
			vec_sub(ray.dir, vec_scale(axis, dv)));
	q->b = 2.0 * (q->b - k * k * ov * dv);
	q->c = vec_len_sq(vec_sub(oc, vec_scale(axis, ov))) - k * k * ov * ov;
}

static int	valid_cone(t_ray ray, t_object *obj, double t)
{
	t_vec3	v;
	double	m;

	if (t <= EPSILON)
		return (0);
	v = vec_neg(obj->dir);
	m = vec_dot(vec_sub(ray_at(ray, t), cone_apex(obj)), v);
	return (m >= 0.0 && m <= obj->height);
}

static int	cone_t(t_ray ray, t_object *obj, double *t)
{
	t_quad	q;
	double	t0;
	double	t1;

	cone_quad(ray, obj, &q);
	if (!solve_quadratic(q, &t0, &t1))
		return (0);
	if (valid_cone(ray, obj, t0))
	{
		*t = t0;
		return (1);
	}
	if (valid_cone(ray, obj, t1))
	{
		*t = t1;
		return (1);
	}
	return (0);
}

int	hit_cone(t_ray ray, t_object *obj, t_hit *hit)
{
	t_hit	side;
	t_hit	cap;
	int		hs;
	int		hc;

	hs = cone_t(ray, obj, &side.t);
	hc = hit_cone_cap(ray, obj, &cap);
	if (hs)
	{
		side.point = ray_at(ray, side.t);
		side.obj = obj;
		side.normal = cone_normal(obj, side.point);
		set_face_normal(ray, &side);
	}
	if (!hs && !hc)
		return (0);
	if (hs && (!hc || side.t < cap.t))
		*hit = side;
	else
		*hit = cap;
	return (1);
}
