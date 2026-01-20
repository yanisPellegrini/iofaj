/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/31 12:07:24 by elandi            #+#    #+#             */
/*   Updated: 2025/04/01 10:28:22 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *src, size_t n)
{
	char	*tmp_d;
	char	*tmp_s;
	size_t	i;

	if (dest == NULL && src == NULL)
		return (NULL);
	i = 0;
	tmp_d = (char *)dest;
	tmp_s = (char *)src;
	if (tmp_d < tmp_s)
	{
		while (i < n)
		{
			tmp_d[i] = tmp_s[i];
			i++;
		}
	}
	else
	{
		while (n-- > 0)
		{
			tmp_d[n] = tmp_s[n];
		}
	}
	return (dest);
}
