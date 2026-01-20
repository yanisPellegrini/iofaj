/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 10:31:51 by elandi            #+#    #+#             */
/*   Updated: 2025/04/01 14:59:13 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	int		i;
	char	tmp;
	char	*found;

	found = NULL;
	i = 0;
	tmp = (char)c;
	while (s[i] != '\0')
	{
		if (s[i] == tmp)
			found = (char *)&s[i];
		i++;
	}
	if (s[i] == tmp)
		found = (char *)&s[i];
	return (found);
}
