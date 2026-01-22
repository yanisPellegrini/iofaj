/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ypellegr <ypellegr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 09:44:29 by elandi            #+#    #+#             */
/*   Updated: 2026/01/22 13:03:25 by ypellegr         ###   ########.fr       */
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
			continue ;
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

void	process_pipes(t_lexer *lexer, t_shell *shell, char **env)
{
	int		count;
	t_lexer	*split_cmds;

	if (has_pipe(lexer))
	{
		count = count_pipes(lexer->input);
		split_cmds = ft_split_pipes(lexer, count);
		if (!split_cmds)
			return ;
		handle_pipes(split_cmds, env, shell, count);
		free_pipes(split_cmds, count);
	}
}

static void	execute_command(t_shell *shell, t_lexer *lexer, char **env)
{
	if (has_pipe(lexer))
	{
		process_pipes(lexer, shell, env);
	}
	else if (has_redirection(lexer))
	{
		if (!shell->cmd)
			shell->cmd = list_to_array(lexer->prev);
		handle_redirections(shell, env, lexer);
		if (shell->cmd)
		{
			free_split(shell->cmd);
			shell->cmd = NULL;
		}
	}
	else
	{
		shell->cmd = list_to_array(lexer->prev);
		handle_builtins(shell, env, lexer);
	}
}

void	parse(t_shell *shell, t_lexer *lexer, char **env)
{
	int		heredoc_count;
	char	**heredoc_files;

	shell->lexer = lexer;
	heredoc_files = NULL;
	heredoc_count = 0;
	if (shell->cmd)
	{
		free_split(shell->cmd);
		shell->cmd = NULL;
	}
	process_tokens(lexer->prev, shell);
	if (has_heredoc(lexer->input))
	{
		heredoc_count = process_heredoc(lexer->prev, shell->envp,
				&heredoc_files);
		if (heredoc_count < 0)
		{
			cleanup_heredoc_files(heredoc_files, 0);
			return ;
		}
	}
	execute_command(shell, lexer, env);
	if (heredoc_count > 0)
		cleanup_heredoc_files(heredoc_files, heredoc_count);
}
