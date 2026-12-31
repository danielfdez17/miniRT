/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_material_bonus.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	load_bump(t_object *obj, char *path)
{
	if (obj->mat.bump)
		mlx_delete_texture(obj->mat.bump);
	obj->mat.bump = mlx_load_png(path);
	if (!obj->mat.bump)
		return (rt_error("Cannot load bump map texture"));
	return (0);
}

int	parse_material(char **tok, int start, t_object *obj)
{
	int	i;

	ft_bzero(&obj->mat, sizeof(t_material));
	i = start;
	while (tok[i])
	{
		if (str_eq(tok[i], "checker"))
			obj->mat.checker = 1;
		else if (str_eq(tok[i], "shine"))
			obj->mat.shine = 1;
		else if (str_eq(tok[i], "bump") && tok[i + 1])
		{
			if (load_bump(obj, tok[i + 1]))
				return (1);
			i++;
		}
		else
			return (rt_error("Unknown material property"));
		i++;
	}
	return (0);
}
