/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 19:29:39 by estellek          #+#    #+#             */
/*   Updated: 2026/01/15 11:10:03 by elandi           ###   ########.fr       */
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
/*toujours free avant un exit :) */
void	execution(char *path, char **cmd, char **env)
{
	pid_t	pid;
	int		status;

	pid = fork();
	if (pid == 0)
	{
		if (execve(path, cmd, env) == -1)
			error_execution(path);
	}
	else if (pid > 0)
	{
		if (waitpid(pid, &status, 0) == -1) 
			exit(1);
		if (WIFEXITED(status))
			g_exit = WEXITSTATUS(status);
	}
}

void	build_path(t_shell *shell, char **env)
{
	char	*final;
	char	**paths;
	int		i;

	i = 0;
	paths = ft_split(get_path(env), ':');
	if (!paths)
		return (error(shell->cmd[0], ": command not found\n", 127));
	while (paths[i])
	{
		final = join_path(paths[i], shell->cmd[0]);
		if (final && access(final, X_OK) == 0)
		{
			execution(final, shell->cmd, env);
			free(final);
			free_split(paths);
			return ;
		}
		free(final);
		i++;
	}
	free_split(paths);
	if (shell->cmd && shell->cmd[0])
		error(shell->cmd[0], ": command not found\n", 127);
}

void	error_exec(char *msg, int exit, char *cmd)
{
	write(2, "minishell: ", 11);
	write(2, cmd, ft_strlen(cmd));
	write(2, msg, ft_strlen(msg));
	g_exit = exit;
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
		execution(shell->cmd[0], shell->cmd, env);
	}
	else
		build_path(shell, env);
}
