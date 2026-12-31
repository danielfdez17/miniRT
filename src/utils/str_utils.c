/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	str_eq(char *a, char *b)
{
	size_t	len;

	if (!a || !b)
		return (0);
	len = ft_strlen(a);
	if (len != ft_strlen(b))
		return (0);
	return (ft_strncmp(a, b, len) == 0);
}

char	*trim_newline(char *line)
{
	size_t	len;

	if (!line)
		return (NULL);
	len = ft_strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
	{
		line[len - 1] = '\0';
		len--;
	}
	return (line);
}

int	token_count(char **tokens)
{
	int	n;

	n = 0;
	if (!tokens)
		return (0);
	while (tokens[n])
		n++;
	return (n);
}

int	ends_with_rt(char *path)
{
	size_t	len;

	if (!path)
		return (0);
	len = ft_strlen(path);
	if (len < 4)
		return (0);
	return (str_eq(path + len - 3, ".rt"));
}
