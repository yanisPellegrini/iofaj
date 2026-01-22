/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   count_pipes.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/05 09:53:58 by elandi            #+#    #+#             */
/*   Updated: 2026/01/22 10:23:44 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	count_pipes(char *buffer)
{
	int	i;
	int	count;

	i = 0;
	count = 1;
	while (buffer[i])
	{
		if (buffer[i] == '|')
			count++;
		i++;
	}
	return (count);
}

void	close_pipes(int count, int fd[count][2])
{
	int	i;

	i = 0;
	while (i < count)
	{
		close(fd[i][0]);
		close(fd[i][1]);
		i++;
	}
}

int	count_cmds(char **cmd)
{
	int	i;

	i = 0;
	while (cmd[i])
		i++;
	return (i);
}

void	free_pipes(t_lexer *lexers, int count)
{
	int		i;
	t_token	*current;
	t_token	*next;

	i = 0;
	while (i < count)
	{
		current = lexers[i].prev;
		while (current)
		{
			next = current->next;
			free(current->value);
			free(current);
			current = next;
		}
		i++;
	}
	free(lexers);
}
