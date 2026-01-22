/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes_handling.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:54:53 by elandi            #+#    #+#             */
/*   Updated: 2026/01/22 10:41:41 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

//creer une struct pour clean bien
void	wait_processes(int count, int last_pid)
{
	int	i;
	int	status;
	int	pid;

	i = 0;
	while (i < count)
	{
		pid = waitpid(-1, &status, 0);
		if (WIFEXITED(status) && pid == last_pid)
			g_exit = WEXITSTATUS(status);
		i++;
	}
	signal_interactive();
}

void	check_pipe_situations(int i, int count, int (*fd)[2])
{
	if (i != 0)
		dup2(fd[i - 1][0], 0);
	if (i < count - 1)
		dup2(fd[i][1], 1);
}

void	error_pipe(int count, int fd[count - 1][2])
{
	int	i;

	i = 0;
	while (i < count - 1)
	{
		if (pipe(fd[i]) == -1)
			return ;
		i++;
	}
}

void	do_pipe(t_lexer *lexer, char **env, t_shell *shell)
{
	int		fd_stdin;
	int		fd_stdout;
	char	**cmd;

	if (set_redirections(lexer, &fd_stdin, &fd_stdout) != 0)
	{
		if (fd_stdin != -1)
			close(fd_stdin);
		if (fd_stdout != -1)
			close(fd_stdout);
		cleanup_shell(shell);
		exit(1);
	}
	do_redirections(fd_stdin, fd_stdout);
	cmd = list_to_array(lexer->prev);
	shell->cmd = cmd;
	if (!is_builtin(shell))
	{
		path_handling(shell, env);
		exit(g_exit);
	}
	handle_builtins(shell, env, lexer);
	exit(0);
}

void	handle_pipes(t_lexer *lexer, char **env, t_shell *shell, int count)
{
	int		i;
	int		pid;
	int		last_pid;
	int		(*fd)[2];

	fd = malloc(sizeof(int [2]) * (count - 1));
	error_pipe(count, fd);
	i = 0;
	last_pid = -1;
	while (i < count)
	{
		pid = fork();
		if (pid == 0)
		{
			check_pipe_situations(i, count, fd);
			close_pipes(count - 1, fd);
			do_pipe(&lexer[i], env, shell);
		}
		if (i == count - 1)
			last_pid = pid;
		i++;
	}
	close_pipes(count - 1, fd);
	wait_processes(count, last_pid);
	free(fd);
}
