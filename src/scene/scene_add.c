/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene_add.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	scene_add_object(t_scene *scene, t_object obj)
{
	t_object	*arr;
	int			i;

	arr = malloc(sizeof(t_object) * (scene->obj_count + 1));
	if (!arr)
		return (0);
	i = 0;
	while (i < scene->obj_count)
	{
		arr[i] = scene->objects[i];
		i++;
	}
	arr[i] = obj;
	free(scene->objects);
	scene->objects = arr;
	scene->obj_count++;
	return (1);
}

int	scene_add_light(t_scene *scene, t_light light)
{
	t_light	*arr;
	int		i;

	arr = malloc(sizeof(t_light) * (scene->light_count + 1));
	if (!arr)
		return (0);
	i = 0;
	while (i < scene->light_count)
	{
		arr[i] = scene->lights[i];
		i++;
	}
	arr[i] = light;
	free(scene->lights);
	scene->lights = arr;
	scene->light_count++;
	scene->has_light = 1;
	return (1);
}
