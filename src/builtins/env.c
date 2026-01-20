/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 15:59:24 by estellek          #+#    #+#             */
/*   Updated: 2025/11/12 09:06:30 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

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
		else
		{
			printf("%s\n", tmp->key);
		}
		tmp = tmp->next;
	}
	return (0);
}

t_env	*create_env(char **env)
{
	t_env	*head;
	t_env	*tmp;
	int		i;
	char	*sep;
	t_env	*new;

	head = NULL;
	i = 0;
	while (env[i])
	{
		new = malloc(sizeof(t_env));
		if (!new)
			return (NULL);
		sep = ft_strchr(env[i], '=');
		new->key = ft_substr(env[i], 0, sep - env[i]);
		new->value = ft_strdup(sep + 1);
		new->next = NULL;
		if (!head)
			head = new;
		else
			tmp->next = new;
		tmp = new;
		i++;
	}
	return (head);
}

char	**env_to_array(t_env *env)
{
	int		size;
	t_env	*current;
	char	**array;
	int		i;

	size = lst_size(env);
	array = malloc(sizeof(char *) * (size + 1));
	if (!array)
		return (NULL);
	current = env;
	i = 0;
	while (current)
	{
		array[i] = join(current);
		current = current->next;
		i++;
	}
	array[i] = NULL;
	return (array);
}

static void	ft_swap(char **dup, int i, int j)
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
