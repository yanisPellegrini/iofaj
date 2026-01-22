/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 09:06:47 by elandi            #+#    #+#             */
/*   Updated: 2026/01/22 10:23:58 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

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

static void	process_pipe_segment(t_lexer *lexers, t_token **current, int i)
{
	t_token	*prev;
	t_token	*pipe_token;

	lexers[i].prev = *current;
	lexers[i].input = NULL;
	prev = NULL;
	while (*current && (*current)->type != PIPE)
	{
		prev = *current;
		*current = (*current)->next;
	}
	if (prev)
		prev->next = NULL;
	if (*current)
	{
		pipe_token = *current;
		*current = (*current)->next;
		free(pipe_token->value);
		free(pipe_token);
	}
}

t_lexer	*ft_split_pipes(t_lexer *lexer, int count)
{
	t_lexer	*lexers;
	t_token	*current;
	int		i;

	lexers = malloc(sizeof(t_lexer) * count);
	if (!lexers)
		return (NULL);
	current = lexer->prev;
	i = 0;
	while (i < count)
	{
		process_pipe_segment(lexers, &current, i);
		i++;
	}
	lexer->prev = NULL;
	lexer->next = NULL;
	return (lexers);
}
