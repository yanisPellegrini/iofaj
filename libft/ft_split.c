/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/02/13 11:03:27 by elandi            #+#    #+#             */
/*   Updated: 2025/04/07 13:16:56 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_words(const char *s, char c)
{
	int	count;
	int	t;
	int	i;

	count = 0;
	t = 0;
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] != c && t == 0)
		{
			t = 1;
			count++;
		}
		if (s[i] == c)
			t = 0;
		i++;
	}
	return (count);
}

void	fill_tab(char **tab, char const *s, char c)
{
	int	i;
	int	j;
	int	len;

	len = 0;
	i = 0;
	j = 0;
	while (s[i] != '\0')
	{
		while (s[i] != '\0' && s[i] == c)
			s++;
		if (s[i] != '\0')
		{
			if (!ft_strchr(s, c))
				len = ft_strlen(s);
			else
				len = ft_strchr(s, c) - s;
			tab[j] = ft_substr(s, 0, len);
			j++;
			s = s + len;
		}
	}
	tab[j] = NULL;
}

char	**ft_split(char const *s, char c)
{
	char	**tab;

	tab = malloc(sizeof(char *) * (count_words(s, c) + 1));
	if (s == NULL || tab == NULL)
		return (NULL);
	fill_tab(tab, s, c);
	return (tab);
}
