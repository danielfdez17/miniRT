/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_ws.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	count_words(char *s)
{
	int	i;
	int	n;

	i = 0;
	n = 0;
	while (s[i])
	{
		while (s[i] && ft_isspace(s[i]))
			i++;
		if (s[i])
			n++;
		while (s[i] && !ft_isspace(s[i]))
			i++;
	}
	return (n);
}

static char	*dup_word(char *s, int *i)
{
	int		start;
	int		len;
	char	*word;

	while (s[*i] && ft_isspace(s[*i]))
		(*i)++;
	start = *i;
	while (s[*i] && !ft_isspace(s[*i]))
		(*i)++;
	len = *i - start;
	word = malloc(len + 1);
	if (!word)
		return (NULL);
	ft_strlcpy(word, s + start, len + 1);
	return (word);
}

static char	**alloc_split(int words)
{
	char	**out;
	int		w;

	out = malloc(sizeof(char *) * (words + 1));
	if (!out)
		return (NULL);
	w = 0;
	while (w <= words)
	{
		out[w] = NULL;
		w++;
	}
	return (out);
}

char	**split_ws(char *s)
{
	char	**out;
	int		words;
	int		i;
	int		w;

	if (!s)
		return (NULL);
	words = count_words(s);
	out = alloc_split(words);
	if (!out)
		return (NULL);
	i = 0;
	w = 0;
	while (w < words)
	{
		out[w] = dup_word(s, &i);
		if (!out[w])
			return (ft_free_split(out));
		w++;
	}
	return (out);
}
