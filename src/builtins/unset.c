/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 12:47:30 by elandi            #+#    #+#             */
/*   Updated: 2025/11/12 08:33:36 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static char	*ft_uppercase(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] >= 'a' && str[i] <= 'z')
			str[i] = str[i] - 32;
		i++;
	}
	return (str);
}

void	free_env_node(t_env *tmp, t_env *prev, t_shell *shell)
{
	if (prev == NULL)
		shell->envp = tmp->next;
	else
		prev->next = tmp->next;
	free(tmp->key);
	free(tmp->value);
	free(tmp);
}

int	ft_unset(t_shell *shell, char *key)
{
	t_env	*tmp;
	t_env	*prev;

	if (key == NULL)
		return (1);
	key = ft_uppercase(key);
	tmp = shell->envp;
	prev = NULL;
	while (tmp != NULL)
	{
		if (ft_strcmp(tmp->key, key) == 0)
		{
			free_env_node(tmp, prev, shell);
			return (0);
		}
		prev = tmp;
		tmp = tmp->next;
	}
	return (0);
}
