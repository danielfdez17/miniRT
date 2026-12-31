/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_object_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	hit_object(t_ray ray, t_object *obj, t_hit *hit)
{
	if (obj->type == OBJ_SPHERE)
		return (hit_sphere(ray, obj, hit));
	if (obj->type == OBJ_PLANE)
		return (hit_plane(ray, obj, hit));
	if (obj->type == OBJ_CYLINDER)
		return (hit_cylinder(ray, obj, hit));
	if (obj->type == OBJ_CONE)
		return (hit_cone(ray, obj, hit));
	return (0);
}
