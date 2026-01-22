/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 19:12:49 by estellek          #+#    #+#             */
/*   Updated: 2026/01/22 10:04:06 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_value(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

void	clean_exit(t_shell *shell)
{
	free_lexer(shell->lexer, shell);
	free(shell->prompt);
	cleanup_shell(shell);
}

int	ft_exit(t_shell *shell)
{
	if (!shell->cmd[1])
	{
		clean_exit(shell);
		exit(g_exit);
	}
	if (shell->cmd[2])
	{
		write(2, "minishell: exit: too many arguments\n", 36);
		g_exit = 1;
		return (1);
	}
	if (!check_value(shell->cmd[1]))
	{
		write(2, "minishell: exit: numeric argument required\n", 42);
		clean_exit(shell);
		exit(2);
	}
	g_exit = ft_atoi(shell->cmd[1]) % 256;
	if (g_exit < 0)
		g_exit = g_exit + 256;
	clean_exit(shell);
	exit(g_exit);
}

int	expand_exit(char *str, t_quotes *q, char *res)
{
	char	*expanded;
	int		j;

	if (str[q->i] != '$' || str[q->i + 1] != '?')
		return (0);
	expanded = ft_itoa(g_exit);
	if (!expanded)
		return (1);
	q->i = q->i + 2;
	j = 0;
	while (expanded[j])
		res[q->start++] = expanded[j++];
	free(expanded);
	return (1);
}
