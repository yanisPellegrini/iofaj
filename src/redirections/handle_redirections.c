/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirections.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 09:07:09 by elandi            #+#    #+#             */
/*   Updated: 2026/01/20 10:06:29 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	set_redirections(t_lexer *lexer, int *fd_stdin, int *fd_stdout)
{
	t_token	*token;
	int		error;

	token = lexer->prev;
	*fd_stdin = -1;
	*fd_stdout = -1;
	while (token)
	{
		if (token->type == INPUT || token->type == OUTPUT
			|| token->type == APPEND)
		{
			error = dispatch_redirections(token, fd_stdin, fd_stdout);
			if (error != 0)
				return (error);
		}
		token = token->next;
	}
	return (0);
}

void	restore_saved(int *saved_stdin, int *saved_stdout)
{
	if (*saved_stdin != -1)
	{
		dup2(*saved_stdin, 0);
		close(*saved_stdin);
		*saved_stdin = -1;
	}
	if (*saved_stdout != -1)
	{
		dup2(*saved_stdout, 1);
		close(*saved_stdout);
		*saved_stdout = -1;
	}
}

void	do_redirections(int fd_stdin, int fd_stdout)
{
	if (fd_stdin != -1)
	{
		dup2(fd_stdin, 0);
		close(fd_stdin);
	}
	if (fd_stdout != -1)
	{
		dup2(fd_stdout, 1);
		close(fd_stdout);
	}
}

static void	handle_builtin_with_redirections(t_shell *shell, char **env,
		t_lexer *lexer)
{
	int	fd_stdin;
	int	fd_stdout;
	int	saved_stdin;
	int	saved_stdout;
	int	error;

	fd_stdin = -1;
	fd_stdout = -1;
	saved_stdin = dup(0);
	saved_stdout = dup(1);
	error = set_redirections(lexer, &fd_stdin, &fd_stdout);
	if (error != 0)
	{
		if (fd_stdin != -1)
			close(fd_stdin);
		if (fd_stdout != -1)
			close(fd_stdout);
		restore_saved(&saved_stdin, &saved_stdout);
		g_exit = 1;
		return ;
	}
	do_redirections(fd_stdin, fd_stdout);
	handle_builtins(shell, env, lexer);
	restore_saved(&saved_stdin, &saved_stdout);
}

void	handle_redirections(t_shell *shell, char **env, t_lexer *lexer)
{
	if (is_builtin(shell))
		handle_builtin_with_redirections(shell, env, lexer);
	else
	{
		shell->lexer = lexer;
		handle_builtins(shell, env, lexer);
	}
}
