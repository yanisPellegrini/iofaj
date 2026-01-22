/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 15:59:24 by estellek          #+#    #+#             */
/*   Updated: 2026/01/22 09:08:10 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

int	print_env(t_shell *shell)
{
	t_env	*tmp;

	tmp = shell->envp;
	if (shell->cmd[1] != NULL)
	{
		printf("env: too many arguments\n");
		return (1);
	}
	while (tmp != NULL)
	{
		if (tmp->value != NULL)
			printf("%s=%s\n", tmp->key, tmp->value);
		tmp = tmp->next;
	}
	return (0);
}

void	ft_swap(char **dup, int i, int j)
{
	char	*tmp;

	if (ft_strcmp(dup[i], dup[j]) > 0)
	{
		tmp = dup[i];
		dup[i] = dup[j];
		dup[j] = tmp;
	}
}

void	sort_env(t_env **env)
{
	char	**dup;
	int		i;
	int		j;

	dup = env_to_array(*env);
	i = 0;
	while (dup[i])
	{
		j = i + 1;
		while (dup[j])
		{
			ft_swap(dup, i, j);
			j++;
		}
		i++;
	}
	print_export(dup);
	i = 0;
	while (dup[i])
	{
		free(dup[i]);
		i++;
	}
	free(dup);
}
