/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_light.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	fill_light(char **tok, t_light *light)
{
	if (!parse_vec3(tok[1], &light->pos))
		return (rt_error("Invalid light position"));
	if (!parse_float(tok[2], &light->brightness)
		|| light->brightness < 0.0 || light->brightness > 1.0)
		return (rt_error("Light brightness must be in range [0.0,1.0]"));
	if (!parse_rgb(tok[3], &light->color))
		return (rt_error("Invalid light color"));
	return (0);
}

int	parse_light(char **tok, t_scene *scene)
{
	t_light	light;

	if (token_count(tok) != 4)
		return (rt_error("Invalid light format"));
	if (scene->has_light)
		return (rt_error("Light can only be declared once"));
	ft_bzero(&light, sizeof(t_light));
	if (fill_light(tok, &light))
		return (1);
	light.color = vec3(1.0, 1.0, 1.0);
	if (!scene_add_light(scene, light))
		return (rt_error("Memory allocation failed"));
	return (0);
}
