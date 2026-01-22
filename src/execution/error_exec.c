/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_exec.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: estellek <estellek@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 10:54:31 by elandi            #+#    #+#             */
/*   Updated: 2026/01/19 21:38:34 by estellek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	error_exec(char *msg, int exit, char *cmd)
{
	write(2, "minishell: ", 11);
	write(2, cmd, ft_strlen(cmd));
	write(2, msg, ft_strlen(msg));
	g_exit = exit;
}

void	error(char *cmd, char *msg, int exit_code)
{
	write(2, "minishell: ", 11);
	write(2, cmd, ft_strlen(cmd));
	write(2, ": ", 2);
	write(2, msg, ft_strlen(msg));
	write(2, "\n", 1);
	g_exit = exit_code;
	exit(exit_code);
}

int	is_dir(char *path)
{
	struct stat	sb;

	if (stat(path, &sb) != 0)
	{
		error(path, strerror(errno), 127);
		return (0);
	}
	return (S_ISDIR(sb.st_mode));
}

void	error_execution(char *path)
{
	if (access(path, X_OK) == -1)
		error(path, "Permission denied", 126);
	else if (is_dir(path))
		error(path, "Is a directory", 126);
	else if (access(path, F_OK) == -1)
		error(path, "No such file or directory", 127);
}
