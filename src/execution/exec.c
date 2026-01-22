/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: estellek <estellek@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 19:29:39 by estellek          #+#    #+#             */
/*   Updated: 2026/01/21 21:55:26 by estellek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

char	*join_path(char *dir, char *cmd)
{
	char	*path;
	size_t	len;

	len = ft_strlen(dir) + ft_strlen(cmd) + 2;
	path = malloc(len);
	if (!path)
		return (NULL);
	ft_strcpy(path, dir);
	ft_strcat(ft_strcat(path, "/"), cmd);
	if (!path)
		free(path);
	return (path);
}

// exit 1 mais faut clean !!
void	execution(char *path, char **cmd, char **env, t_shell *shell)
{
	pid_t	pid;
	int		status;
	int		fd_stdin;
	int		fd_stdout;

	signal_exec();
	pid = fork();
	if (pid == 0)
	{
		if (shell->lexer)
		{
			if (set_redirections(shell->lexer, &fd_stdin, &fd_stdout) == 0)
				do_redirections(fd_stdin, fd_stdout);
		}
		if (execve(path, cmd, env) == -1)
			error_execution(path);
	}
	else if (pid > 0)
	{
		if (waitpid(pid, &status, 0) == -1)
			exit(1);
		if (WIFEXITED(status))
			g_exit = WEXITSTATUS(status);
		signal_interactive();
	}
}

char	**get_full_path(t_shell *shell)
{
	char	*path_value;
	char	**paths;

	path_value = get_path(shell->envp);
	if (!path_value)
		return (NULL);
	paths = ft_split(path_value, ':');
	if (!paths)
		return (NULL);
	return (paths);
}

void	build_path(t_shell *shell, char **env)
{
	char	*final;
	char	**paths;
	int		i;

	paths = get_full_path(shell);
	if (!paths)
		return (error_exec(": command not found\n", 127, shell->cmd[0]));
	i = 0;
	final = NULL;
	while (paths[i])
	{
		final = join_path(paths[i], shell->cmd[0]);
		if (final && access(final, X_OK) == 0)
			break ;
		free(final);
		final = NULL;
		i++;
	}
	free_split(paths);
	if (!final)
		return (error_exec(": command not found\n", 127, shell->cmd[0]));
	execution(final, shell->cmd, env, shell);
	free(final);
}

void	path_handling(t_shell *shell, char **env)
{
	if (!shell->cmd[0][0])
		return ;
	if (ft_strchr(shell->cmd[0], '/'))
	{
		if (is_dir(shell->cmd[0]))
			return (error_exec(": Is a directory\n", 126, shell->cmd[0]));
		if (access(shell->cmd[0], F_OK) == -1)
			return (error_exec(": No such file or directory\n", 127,
					shell->cmd[0]));
		if (access(shell->cmd[0], X_OK) == -1)
			return (error_exec(": Permission denied\n", 126, shell->cmd[0]));
		execution(shell->cmd[0], shell->cmd, env, shell);
	}
	else
		build_path(shell, env);
}
