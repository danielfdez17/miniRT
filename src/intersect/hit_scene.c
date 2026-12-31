/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit_scene.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	closest_hit(t_scene *scene, t_ray ray, t_hit *hit)
{
	t_hit	tmp;
	int		i;
	int		found;

	found = 0;
	i = 0;
	while (i < scene->obj_count)
	{
		if (hit_object(ray, &scene->objects[i], &tmp))
		{
			if (!found || tmp.t < hit->t)
			{
				*hit = tmp;
				found = 1;
			}
		}
		i++;
	}
	return (found);
}
