/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rgb.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	count_commas(char *s)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (s[i])
	{
		if (s[i] == ',')
			n++;
		i++;
	}
	return (n);
}

static int	fill_rgb(char **parts, t_color *out)
{
	int	r;
	int	g;
	int	b;

	if (!parse_int(parts[0], &r) || !parse_int(parts[1], &g)
		|| !parse_int(parts[2], &b))
		return (0);
	out->x = r / 255.0;
	out->y = g / 255.0;
	out->z = b / 255.0;
	return (1);
}

int	parse_rgb(char *s, t_color *out)
{
	char	**parts;
	int		ok;

	if (!s || count_commas(s) != 2)
		return (0);
	parts = ft_split(s, ',');
	if (!parts || token_count(parts) != 3)
	{
		ft_free_split(parts);
		return (0);
	}
	ok = fill_rgb(parts, out);
	ft_free_split(parts);
	return (ok);
}
