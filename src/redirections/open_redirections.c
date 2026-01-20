/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   open_redirections.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 09:07:22 by elandi            #+#    #+#             */
/*   Updated: 2026/01/13 10:12:35 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	open_input(char *file, int *fd_stdin)
{
	int	fd;

	fd = open(file, O_RDONLY);
	if (fd == -1)
	{
		if (access(file, F_OK) == -1)
			error(file, ": No such file or directory\n", 1);
		else
			error(file, ": Permission denied\n", 1);
		return (1);
	}
	if (*fd_stdin != -1)
		close(*fd_stdin);
	*fd_stdin = fd;
	return (0);
}

int	open_output(char *file, int *fd_stdout, t_type type)
{
	int	fd;

	if (type == OUTPUT)
		fd = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	else if (type == APPEND)
		fd = open(file, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		if (access(file, F_OK) == -1)
			error(file, ": No such file or directory\n", 1);
		else
			error(file, ": Permission denied\n", 1);
		return (1);
	}
	if (*fd_stdout != -1)
		close(*fd_stdout);
	*fd_stdout = fd;
	return (0);
}
