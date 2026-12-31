/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_ambient.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_ambient(char **tok, t_scene *scene)
{
	if (scene->has_ambient)
		return (rt_error("Ambient lighting can only be declared once"));
	if (token_count(tok) != 3)
		return (rt_error("Invalid ambient lighting format"));
	if (!parse_float(tok[1], &scene->ambient_ratio)
		|| scene->ambient_ratio < 0.0 || scene->ambient_ratio > 1.0)
		return (rt_error("Ambient ratio must be in range [0.0,1.0]"));
	if (!parse_rgb(tok[2], &scene->ambient_color))
		return (rt_error("Invalid ambient color"));
	scene->has_ambient = 1;
	return (0);
}
