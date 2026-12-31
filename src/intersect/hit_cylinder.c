/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_cylinder.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static t_vec3	perp(t_vec3 v, t_vec3 axis)
{
	return (vec_sub(v, vec_scale(axis, vec_dot(v, axis))));
}

static void	cyl_quad(t_ray ray, t_object *obj, t_quad *q)
{
	t_vec3	oc;
	t_vec3	dp;
	t_vec3	op;
	double	r;

	oc = vec_sub(ray.origin, obj->pos);
	dp = perp(ray.dir, obj->dir);
	op = perp(oc, obj->dir);
	r = obj->diameter * 0.5;
	q->a = vec_dot(dp, dp);
	q->b = 2.0 * vec_dot(op, dp);
	q->c = vec_dot(op, op) - r * r;
}

static int	valid_body(t_ray ray, t_object *obj, double t)
{
	double	h;

	if (t <= EPSILON)
		return (0);
	h = vec_dot(vec_sub(ray_at(ray, t), obj->pos), obj->dir);
	return (fabs(h) <= obj->height * 0.5);
}

static int	body_t(t_ray ray, t_object *obj, double *t)
{
	t_quad	q;
	double	t0;
	double	t1;

	cyl_quad(ray, obj, &q);
	if (!solve_quadratic(q, &t0, &t1))
		return (0);
	if (valid_body(ray, obj, t0))
	{
		*t = t0;
		return (1);
	}
	if (valid_body(ray, obj, t1))
	{
		*t = t1;
		return (1);
	}
	return (0);
}

int	hit_cylinder(t_ray ray, t_object *obj, t_hit *hit)
{
	t_hit	body;
	t_hit	caps;
	int		hb;
	int		hc;
	double	h;

	hb = body_t(ray, obj, &body.t);
	hc = hit_cyl_caps(ray, obj, &caps);
	if (hb)
	{
		body.point = ray_at(ray, body.t);
		h = vec_dot(vec_sub(body.point, obj->pos), obj->dir);
		body.normal = vec_norm(vec_sub(vec_sub(body.point, obj->pos),
					vec_scale(obj->dir, h)));
		body.obj = obj;
		set_face_normal(ray, &body);
	}
	if (!hb && !hc)
		return (0);
	if (hb && (!hc || body.t < caps.t))
		*hit = body;
	else
		*hit = caps;
	return (1);
}
