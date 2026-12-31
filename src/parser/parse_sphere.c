/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_sphere.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_sphere(char **tok, t_scene *scene)
{
	t_object	obj;

	if (token_count(tok) < 4)
		return (rt_error("Invalid sphere format"));
	ft_bzero(&obj, sizeof(t_object));
	obj.type = OBJ_SPHERE;
	if (!parse_vec3(tok[1], &obj.pos))
		return (rt_error("Invalid sphere position"));
	if (!parse_float(tok[2], &obj.diameter) || obj.diameter <= 0.0)
		return (rt_error("Sphere diameter must be positive"));
	if (!parse_rgb(tok[3], &obj.color))
		return (rt_error("Invalid sphere color"));
	if (parse_material(tok, 4, &obj))
		return (1);
	if (!scene_add_object(scene, obj))
		return (rt_error("Memory allocation failed"));
	return (0);
}
