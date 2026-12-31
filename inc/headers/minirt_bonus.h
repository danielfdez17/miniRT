/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt_bonus.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_BONUS_H
# define MINIRT_BONUS_H

# include "scene.h"

int		parse_cone(char **tok, t_scene *scene);
int		hit_cone(t_ray ray, t_object *obj, t_hit *hit);
t_vec3	cone_normal(t_object *obj, t_vec3 point);
int		hit_cone_cap(t_ray ray, t_object *obj, t_hit *hit);
t_color	object_color(t_hit *hit);
t_color	checker_color(t_hit *hit);
void	apply_bump(t_hit *hit);
void	hit_uv(t_hit *hit, double *u, double *v);
double	sample_h(mlx_texture_t *tex, int x, int y);
t_vec3	tangent_from_normal(t_vec3 n);

#endif
