/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quadratic.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	solve_quadratic(t_quad q, double *t0, double *t1)
{
	double	disc;
	double	sqrt_d;
	double	tmp;

	if (fabs(q.a) < 1e-12)
		return (0);
	disc = q.b * q.b - 4.0 * q.a * q.c;
	if (disc < 0.0)
		return (0);
	sqrt_d = sqrt(disc);
	*t0 = (-q.b - sqrt_d) / (2.0 * q.a);
	*t1 = (-q.b + sqrt_d) / (2.0 * q.a);
	if (*t0 > *t1)
	{
		tmp = *t0;
		*t0 = *t1;
		*t1 = tmp;
	}
	return (1);
}

void	set_face_normal(t_ray ray, t_hit *hit)
{
	if (vec_dot(ray.dir, hit->normal) > 0.0)
	{
		hit->normal = vec_neg(hit->normal);
		hit->inside = 1;
	}
	else
		hit->inside = 0;
}
