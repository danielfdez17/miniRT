/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_float.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	read_sign(char *s, int *i)
{
	int	sign;

	sign = 1;
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
			sign = -1;
		(*i)++;
	}
	return (sign);
}

static int	read_digits(char *s, int *i, double *val)
{
	int	seen;

	seen = 0;
	while (ft_isdigit(s[*i]))
	{
		*val = *val * 10.0 + (s[*i] - '0');
		(*i)++;
		seen = 1;
	}
	return (seen);
}

static int	read_frac(char *s, int *i, double *val)
{
	double	div;
	int		seen;

	seen = 0;
	if (s[*i] != '.')
		return (0);
	(*i)++;
	div = 10.0;
	while (ft_isdigit(s[*i]))
	{
		*val += (s[*i] - '0') / div;
		div *= 10.0;
		(*i)++;
		seen = 1;
	}
	if (!seen)
		return (-1);
	return (1);
}

int	parse_float(char *s, double *out)
{
	int		i;
	int		sign;
	int		seen;
	int		frac;
	double	val;

	if (!s || !s[0] || !out)
		return (0);
	i = 0;
	sign = read_sign(s, &i);
	val = 0.0;
	seen = read_digits(s, &i, &val);
	frac = read_frac(s, &i, &val);
	if (frac < 0 || (!seen && frac == 0) || s[i] != '\0')
		return (0);
	*out = val * sign;
	return (1);
}
