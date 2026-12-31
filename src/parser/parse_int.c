/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_int.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	parse_int(char *s, int *out)
{
	int	i;
	int	val;

	if (!s || !s[0] || !out)
		return (0);
	i = 0;
	val = 0;
	while (ft_isdigit(s[i]))
	{
		val = val * 10 + (s[i] - '0');
		if (val > 255)
			return (0);
		i++;
	}
	if (i == 0 || s[i] != '\0')
		return (0);
	*out = val;
	return (1);
}
