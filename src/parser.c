/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ypellegr <ypellegr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 09:44:29 by elandi            #+#    #+#             */
/*   Updated: 2026/01/20 12:10:31 by ypellegr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_commands(t_token *tokens)
{
	int		i;
	t_token	*current;

	i = 0;
	current = tokens;
	while (current)
	{
		if (current->type == WORD)
		{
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
	return (i);
}

char	*tokens_to_single_cmd(t_token *start, t_token *end)
{
	char	*cmd;
	t_token	*current;
	int		len;

	len = 0;
	current = start;
	while (current && current != end && current->type == WORD)
	{
		len += ft_strlen(current->value) + 1;
		current = current->next;
	}
	cmd = malloc(len + 1);
	if (!cmd || len == 0)
		return (NULL);
	cmd[0] = '\0';
	current = start;
	while (current && current != end && current->type == WORD)
	{
		ft_strcat(cmd, current->value);
		current = current->next;
		if (current && current != end && current->type == WORD)
			ft_strcat(cmd, " ");
	}
	return (cmd);
}

void	process_tokens(t_token *tokens, t_shell *shell)
{
	t_token	*current;
	t_token	*prev;
	char	*processed;

	current = tokens;
	prev = NULL;
	while (current)
	{
		if (prev && prev->type == HEREDOC)
		{
			prev = current;
			current = current->next;
			continue;
		}
		if (current->type == WORD)
		{
			processed = quoted_string(current->value, shell->envp);
			free(current->value);
			current->value = processed;
		}
		prev = current;
		current = current->next;
	}
}

t_lexer	*ft_split_pipes(t_lexer *lexer, int count)
{
	t_lexer	*lexers;
	t_token	*current;
	t_token	*prev;
	int		i;

	lexers = malloc(sizeof(t_lexer) * count);
	current = lexer->prev;
	i = -1;
	while (++i < count)
	{
		lexers[i].prev = current;
		lexers[i].input = NULL;
		prev = NULL;
		while (current && current->type != PIPE)
		{
			prev = current;
			current = current->next;
		}
		if (prev)
			prev->next = NULL;
		if (current)
			current = current->next;
	}
	return (lexers);
}

void	parse(t_shell *shell, t_lexer *lexer, char **env)
{
	int		count;
	t_lexer	*lexers;

	process_tokens(lexer->prev, shell);
	if (has_heredoc(lexer->input))
		process_heredoc(lexer->prev);
	if (has_pipe(lexer))
	{
		count = count_pipes(lexer->input);
		lexers = ft_split_pipes(lexer, count);
		if (!lexers)
			return ;
		handle_pipes(lexers, env, shell, count);
		free(lexers);
	}
	else if (has_redirection(lexer))
	{
		shell->cmd = list_to_array(lexer->prev);
		handle_redirections(shell, env, lexer);
		free_split(shell->cmd);
	}
	else
	{
		shell->cmd = list_to_array(lexer->prev);
		handle_builtins(shell, env, lexer);
		free_split(shell->cmd);
	}
}
