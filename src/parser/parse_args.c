/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	check_args(int argc, char **argv)
{
	if (argc != 2)
		return (rt_error("Usage: ./miniRT <scene.rt>"));
	if (!ends_with_rt(argv[1]))
		return (rt_error("Scene file must have a .rt extension"));
	return (0);
}

int	scene_complete(t_scene *scene)
{
	if (!scene->has_ambient)
		return (rt_error("Missing ambient lighting"));
	if (!scene->has_camera)
		return (rt_error("Missing camera"));
	if (!scene->has_light)
		return (rt_error("Missing light"));
	return (0);
}
