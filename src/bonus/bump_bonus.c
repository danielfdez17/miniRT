/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bump_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec3	tangent_from_normal(t_vec3 n)
{
	t_vec3	helper;

	helper = vec3(0.0, 1.0, 0.0);
	if (fabs(vec_dot(n, helper)) > 0.999)
		helper = vec3(1.0, 0.0, 0.0);
	return (vec_norm(vec_cross(helper, n)));
}

double	sample_h(mlx_texture_t *tex, int x, int y)
{
	int		i;
	uint8_t	*p;

	x = (int)rt_clamp(x, 0, (int)tex->width - 1);
	y = (int)rt_clamp(y, 0, (int)tex->height - 1);
	i = (y * (int)tex->width + x) * 4;
	p = tex->pixels;
	return ((p[i] + p[i + 1] + p[i + 2]) / (3.0 * 255.0));
}

void	hit_uv(t_hit *hit, double *u, double *v)
{
	t_vec3	n;
	t_vec3	tng;
	t_vec3	bit;

	if (hit->obj->type == OBJ_SPHERE)
	{
		n = vec_norm(vec_sub(hit->point, hit->obj->pos));
		*u = 0.5 + atan2(n.z, n.x) / (2.0 * RT_PI);
		*v = 0.5 - asin(rt_clamp(n.y, -1.0, 1.0)) / RT_PI;
		return ;
	}
	tng = tangent_from_normal(hit->normal);
	bit = vec_cross(hit->normal, tng);
	*u = vec_dot(hit->point, tng) * 0.2;
	*v = vec_dot(hit->point, bit) * 0.2;
	*u = *u - floor(*u);
	*v = *v - floor(*v);
}
