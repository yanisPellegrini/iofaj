/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_env.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/22 09:06:49 by elandi            #+#    #+#             */
/*   Updated: 2026/01/22 09:08:26 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

void	add_env(t_env **env, char *copy)
{
	t_env	*new;
	t_env	*tmp;
	char	*sep;

	sep = ft_strchr(copy, '=');
	new = malloc(sizeof(t_env));
	if (!new || !sep)
		return ;
	new->key = ft_substr(copy, 0, sep - copy);
	new->value = ft_strdup(sep + 1);
	if (!new->key || !new->value)
		return (free_node(new));
	new->next = NULL;
	if (!*env)
		*env = new;
	else
	{
		tmp = *env;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

t_env	*create_env(char **env)
{
	t_env	*head;
	int		i;

	head = NULL;
	i = 0;
	while (env[i])
	{
		add_env(&head, env[i]);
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
