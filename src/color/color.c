/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   color.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_color	color_add(t_color a, t_color b)
{
	return (vec_add(a, b));
}

t_color	color_mul(t_color a, t_color b)
{
	return (vec_mul(a, b));
}

t_color	color_scale(t_color c, double s)
{
	return (vec_scale(c, s));
}

t_color	color_clamp(t_color c)
{
	c.x = rt_clamp(c.x, 0.0, 1.0);
	c.y = rt_clamp(c.y, 0.0, 1.0);
	c.z = rt_clamp(c.z, 0.0, 1.0);
	return (c);
}

uint32_t	color_to_rgba(t_color c)
{
	int	r;
	int	g;
	int	b;

	c = color_clamp(c);
	r = (int)(c.x * 255.0);
	g = (int)(c.y * 255.0);
	b = (int)(c.z * 255.0);
	return ((r << 24) | (g << 16) | (b << 8) | 0xFF);
}
