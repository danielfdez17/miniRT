/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_color	checker_color(t_hit *hit)
{
	int		ix;
	int		iy;
	int		iz;
	t_color	alt;

	ix = (int)floor(hit->point.x);
	iy = (int)floor(hit->point.y);
	iz = (int)floor(hit->point.z);
	if (((ix + iy + iz) & 1) == 0)
		return (hit->obj->color);
	alt.x = 1.0 - hit->obj->color.x;
	alt.y = 1.0 - hit->obj->color.y;
	alt.z = 1.0 - hit->obj->color.z;
	return (alt);
}

t_color	object_color(t_hit *hit)
{
	if (hit->obj->mat.checker)
		return (checker_color(hit));
	return (hit->obj->color);
}
