/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_cyl_cap.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	hit_disk(t_ray ray, t_object *obj, t_vec3 center, t_hit *hit)
{
	t_object	plane;
	double		radius;
	t_vec3		v;

	plane = *obj;
	plane.pos = center;
	if (!hit_plane(ray, &plane, hit))
		return (0);
	radius = obj->diameter * 0.5;
	v = vec_sub(hit->point, center);
	if (vec_dot(v, v) > radius * radius)
		return (0);
	hit->obj = obj;
	return (1);
}

static int	pick_cap(t_hit *top, t_hit *bot, int ht, int hb)
{
	if (!ht && !hb)
		return (0);
	if (ht && (!hb || top->t <= bot->t))
		return (1);
	*top = *bot;
	return (1);
}

int	hit_cyl_caps(t_ray ray, t_object *obj, t_hit *hit)
{
	t_hit	top;
	t_hit	bot;
	t_vec3	center;
	int		ht;
	int		hb;

	center = vec_add(obj->pos, vec_scale(obj->dir, obj->height * 0.5));
	ht = hit_disk(ray, obj, center, &top);
	center = vec_sub(obj->pos, vec_scale(obj->dir, obj->height * 0.5));
	hb = hit_disk(ray, obj, center, &bot);
	if (!pick_cap(&top, &bot, ht, hb))
		return (0);
	*hit = top;
	return (1);
}
