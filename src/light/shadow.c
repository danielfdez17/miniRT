/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	in_shadow(t_scene *scene, t_hit *hit, t_light *light)
{
	t_ray	shadow;
	t_hit	block;
	t_vec3	to_light;
	double	dist;

	to_light = vec_sub(light->pos, hit->point);
	dist = vec_len(to_light);
	if (dist < EPSILON)
		return (0);
	shadow.origin = vec_add(hit->point, vec_scale(hit->normal, EPSILON));
	shadow.dir = vec_norm(to_light);
	if (closest_hit(scene, shadow, &block) && block.t < dist - EPSILON)
		return (1);
	return (0);
}
