/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/13 19:12:49 by estellek          #+#    #+#             */
/*   Updated: 2026/01/13 12:58:54 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	expand_exit(char *str, t_quotes *q, char *res)
{
	char	*expanded;
	int		j;

	if (str[q->i] != '$' || str[q->i + 1] != '?')
		return (0);
	expanded = ft_itoa(g_exit);
	if (!expanded)
		return (1);
	q->i += 2;
	j = 0;
	while (expanded[j])
		res[q->start++] = expanded[j++];
	free(expanded);
	return (1);
}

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

int	ft_exit(t_shell *shell)
{
	if (!shell->cmd[1])
	{
		cleanup_shell(shell);
		exit(g_exit);
	}
	if (shell->cmd[2])
	{
		write(2, " too many arguments\n", 20);
		exit(1);
	}
	if (!check_value(shell->cmd[1]))
	{
		write(2, " numeric argument required\n", 27);
		cleanup_shell(shell);
		exit(2);
	}
	g_exit = ft_atoi(shell->cmd[1]) % 256;
	if (g_exit < 0)
		g_exit = g_exit + 256;
	cleanup_shell(shell);
	exit(g_exit);
}
