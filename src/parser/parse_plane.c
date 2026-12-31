/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_plane.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_plane(char **tok, t_scene *scene)
{
	t_object	obj;

	if (token_count(tok) < 4)
		return (rt_error("Invalid plane format"));
	ft_bzero(&obj, sizeof(t_object));
	obj.type = OBJ_PLANE;
	if (!parse_vec3(tok[1], &obj.pos))
		return (rt_error("Invalid plane position"));
	if (!parse_unit_vec(tok[2], &obj.dir))
		return (rt_error("Invalid plane normal"));
	if (!parse_rgb(tok[3], &obj.color))
		return (rt_error("Invalid plane color"));
	if (parse_material(tok, 4, &obj))
		return (1);
	if (!scene_add_object(scene, obj))
		return (rt_error("Memory allocation failed"));
	return (0);
}
