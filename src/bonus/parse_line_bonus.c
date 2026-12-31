/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_line_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	dispatch(char **tok, t_scene *scene)
{
	if (str_eq(tok[0], "A"))
		return (parse_ambient(tok, scene));
	if (str_eq(tok[0], "C"))
		return (parse_camera(tok, scene));
	if (str_eq(tok[0], "L"))
		return (parse_light(tok, scene));
	if (str_eq(tok[0], "sp"))
		return (parse_sphere(tok, scene));
	if (str_eq(tok[0], "pl"))
		return (parse_plane(tok, scene));
	if (str_eq(tok[0], "cy"))
		return (parse_cylinder(tok, scene));
	if (str_eq(tok[0], "co"))
		return (parse_cone(tok, scene));
	return (rt_error("Unknown element identifier"));
}

int	parse_line(char *line, t_scene *scene)
{
	char	**tok;
	int		err;

	tok = split_ws(line);
	if (!tok)
		return (rt_error("Memory allocation failed"));
	if (!tok[0])
	{
		ft_free_split(tok);
		return (0);
	}
	err = dispatch(tok, scene);
	ft_free_split(tok);
	return (err);
}
