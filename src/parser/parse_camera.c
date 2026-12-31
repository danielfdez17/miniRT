/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_camera.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_camera(char **tok, t_scene *scene)
{
	t_camera	*cam;

	if (scene->has_camera)
		return (rt_error("Camera can only be declared once"));
	if (token_count(tok) != 4)
		return (rt_error("Invalid camera format"));
	cam = &scene->camera;
	if (!parse_vec3(tok[1], &cam->pos))
		return (rt_error("Invalid camera position"));
	if (!parse_unit_vec(tok[2], &cam->dir))
		return (rt_error("Invalid camera orientation"));
	if (!parse_float(tok[3], &cam->fov) || cam->fov <= 0.0 || cam->fov >= 180.0)
		return (rt_error("Camera FOV must be in range ]0,180["));
	scene->has_camera = 1;
	return (0);
}
