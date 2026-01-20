/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:41:49 by elandi            #+#    #+#             */
/*   Updated: 2025/11/12 12:46:45 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	print_export(char **env_array)
{
	int	i;

	i = 0;
	while (env_array[i])
	{
		printf("declare -x %s\n", env_array[i]);
		i++;
	}
}

char	*join(t_env *current)
{
	char	*entry;
	char	*tmp;

	if (current->value)
	{
		tmp = ft_strjoin(current->key, "=");
		entry = ft_strjoin(tmp, current->value);
		free(tmp);
	}
	else
		entry = ft_strdup(current->key);
	return (entry);
}

int	ft_export(t_shell *shell)
{
	int	i;

	if (shell->cmd[1] == NULL)
		sort_env(&(shell->envp));
	else
	{
		i = 1;
		while (shell->cmd[i])
		{
			ft_set(&(shell->envp), shell->cmd[i]);
			i++;
		}
	}
	return (0);
}
