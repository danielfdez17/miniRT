/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_vec.c                                        :+:      :+:    :+:   */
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

static int	fill_vec(char **parts, t_vec3 *out)
{
	if (!parse_float(parts[0], &out->x) || !parse_float(parts[1], &out->y)
		|| !parse_float(parts[2], &out->z))
		return (0);
	return (1);
}

int	parse_vec3(char *s, t_vec3 *out)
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
	ok = fill_vec(parts, out);
	ft_free_split(parts);
	return (ok);
}

int	parse_unit_vec(char *s, t_vec3 *out)
{
	if (!parse_vec3(s, out))
		return (0);
	if (out->x < -1.0 || out->x > 1.0 || out->y < -1.0 || out->y > 1.0
		|| out->z < -1.0 || out->z > 1.0)
		return (0);
	if (vec_len_sq(*out) < 1e-12)
		return (0);
	*out = vec_norm(*out);
	return (1);
}
