/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_cylinder.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_cylinder(char **tok, t_scene *scene)
{
	t_object	obj;

	if (token_count(tok) < 6)
		return (rt_error("Invalid cylinder format"));
	ft_bzero(&obj, sizeof(t_object));
	obj.type = OBJ_CYLINDER;
	if (!parse_vec3(tok[1], &obj.pos))
		return (rt_error("Invalid cylinder position"));
	if (!parse_unit_vec(tok[2], &obj.dir))
		return (rt_error("Invalid cylinder axis"));
	if (!parse_float(tok[3], &obj.diameter) || obj.diameter <= 0.0)
		return (rt_error("Cylinder diameter must be positive"));
	if (!parse_float(tok[4], &obj.height) || obj.height <= 0.0)
		return (rt_error("Cylinder height must be positive"));
	if (!parse_rgb(tok[5], &obj.color))
		return (rt_error("Invalid cylinder color"));
	if (parse_material(tok, 6, &obj))
		return (1);
	if (!scene_add_object(scene, obj))
		return (rt_error("Memory allocation failed"));
	return (0);
}
