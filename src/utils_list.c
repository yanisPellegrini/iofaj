/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: estellek <estellek@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 09:06:47 by elandi            #+#    #+#             */
/*   Updated: 2026/01/14 16:58:07 by estellek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	lst_size(t_env *env)
{
	int	i;

	i = 0;
	while (env)
	{
		i++;
		env = env->next;
	}
	return (i);
}

static void	if_empty(t_token *current, char **cmd, int i)
{
	if (current->value && current->value[0] != '\0')
	{
		cmd[i] = ft_strdup(current->value);
		i++;
	}
}

static void	fill_cmd_array(t_token *tokens, char **cmd, int count)
{
	int		i;
	t_token	*current;

	i = 0;
	current = tokens;
	while (i < count && current)
	{
		if (current->type == WORD)
		{
			if_empty(current, cmd, i);
			if (current->value && current->value[0] != '\0')
				i++;
			current = current->next;
		}
		else if (current->type == OUTPUT || current->type == INPUT
			|| current->type == APPEND || current->type == HEREDOC)
		{
			current = current->next;
			if (current)
				current = current->next;
		}
		else
			break ;
	}
}

char	**list_to_array(t_token *tokens)
{
	char	**cmd;
	int		i;

	i = count_commands(tokens);
	if (i == 0)
		return (NULL);
	cmd = malloc(sizeof(char *) * (i + 1));
	if (!cmd)
		return (NULL);
	fill_cmd_array(tokens, cmd, i);
	cmd[i] = NULL;
	return (cmd);
}
