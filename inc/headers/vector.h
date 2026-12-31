/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vector.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef VECTOR_H
# define VECTOR_H

# include <stdint.h>

typedef struct s_vec3
{
	double	x;
	double	y;
	double	z;
}	t_vec3;

typedef t_vec3	t_color;

typedef struct s_ray
{
	t_vec3	origin;
	t_vec3	dir;
}	t_ray;

t_vec3		vec3(double x, double y, double z);
t_vec3		vec_add(t_vec3 a, t_vec3 b);
t_vec3		vec_sub(t_vec3 a, t_vec3 b);
t_vec3		vec_scale(t_vec3 v, double s);
t_vec3		vec_neg(t_vec3 v);
double		vec_dot(t_vec3 a, t_vec3 b);
t_vec3		vec_cross(t_vec3 a, t_vec3 b);
double		vec_len_sq(t_vec3 v);
double		vec_len(t_vec3 v);
t_vec3		vec_norm(t_vec3 v);
t_vec3		vec_mul(t_vec3 a, t_vec3 b);
t_vec3		vec_reflect(t_vec3 v, t_vec3 n);
t_vec3		ray_at(t_ray ray, double t);
t_color		color_add(t_color a, t_color b);
t_color		color_mul(t_color a, t_color b);
t_color		color_scale(t_color c, double s);
t_color		color_clamp(t_color c);
uint32_t	color_to_rgba(t_color c);

#endif
