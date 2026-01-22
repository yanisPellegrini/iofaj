/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   set.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/06 09:44:48 by elandi            #+#    #+#             */
/*   Updated: 2026/01/22 09:05:46 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	add(t_env **env_copy, char *key, char *value)
{
	t_env	*new;
	t_env	*tmp;

	new = malloc(sizeof(t_env));
	if (!new)
		return ;
	new->key = ft_strdup(key);
	if (!new->key)
		return (free(new));
	if (value)
		new->value = ft_strdup(value);
	else
		new->value = NULL;
	if (value && !new->value)
		return (free_node(new));
	new->next = NULL;
	if (!*env_copy)
		*env_copy = new;
	else
	{
		tmp = *env_copy;
		while (tmp->next)
			tmp = tmp->next;
		tmp->next = new;
	}
}

static int	already_exists(t_env *env_copy, char *key)
{
	t_env	*tmp;

	tmp = env_copy;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (1);
		tmp = tmp->next;
	}
	return (0);
}

int	add_error(char *cmd)
{
	int	i;

	i = 0;
	if (!cmd || !cmd[0] || cmd[0] == '=')
		return (1);
	if (!((cmd[0] >= 'a' && cmd[0] <= 'z') || (cmd[0] >= 'A' && cmd[0] <= 'Z')
			|| cmd[0] == '_'))
		return (1);
	i = 1;
	while (cmd[i] && cmd[i] != '=')
	{
		if (!((cmd[i] >= 'a' && cmd[i] <= 'z') || (cmd[i] >= 'A'
					&& cmd[i] <= 'Z') || (cmd[i] >= '0' && cmd[i] <= '9')
				|| cmd[i] == '_'))
			return (1);
		i++;
	}
	return (0);
}

void	ft_set(t_env **env_copy, char *cmd)
{
	char	*key;
	char	*value;

	if (add_error(cmd))
	{
		write(2, cmd, ft_strlen(cmd));
		write(2, "': not a valid identifier\n", 26);
		g_exit = 1;
		return ;
	}
	if (ft_strchr(cmd, '='))
	{
		key = ft_substr(cmd, 0, ft_strchr(cmd, '=') - cmd);
		value = ft_strdup(ft_strchr(cmd, '=') + 1);
	}
	else
	{
		key = ft_strdup(cmd);
		value = NULL;
	}
	if (!already_exists(*env_copy, key))
		add(env_copy, key, value);
	free(key);
	free(value);
	g_exit = 0;
}
