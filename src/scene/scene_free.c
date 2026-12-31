/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene_free.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	scene_free(t_scene *scene)
{
	int	i;

	if (!scene)
		return ;
	i = 0;
	while (i < scene->obj_count)
	{
		if (scene->objects[i].mat.bump)
			mlx_delete_texture(scene->objects[i].mat.bump);
		i++;
	}
	free(scene->objects);
	free(scene->lights);
	scene->objects = NULL;
	scene->lights = NULL;
	scene->obj_count = 0;
	scene->light_count = 0;
}
