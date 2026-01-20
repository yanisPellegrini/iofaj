/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 15:31:16 by ypellegr          #+#    #+#             */
/*   Updated: 2026/01/13 12:54:45 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

static int	is_n_flag(char *str, int *flag_n)
{
	int	i;

	if (!str || str[0] != '-' || str[1] != 'n')
		return (0);
	i = 2;
	while (str[i])
	{
		if (str[i] != 'n')
		{
			*flag_n = 1;
			return (0);
		}
		i++;
	}
	return (1);
}

int	ft_echo(t_shell *shell)
{
	int	i;
	int	flag_n;

	i = 1;
	flag_n = 0;
	while (shell->cmd[i] && is_n_flag(shell->cmd[i], &flag_n))
		i++;
	while (shell->cmd[i])
	{
		if (shell->cmd[i][0] != '\0')
		{
			ft_putstr_fd(shell->cmd[i], 1);
			if (shell->cmd[i + 1])
				ft_putchar_fd(' ', 1);
		}
		i++;
	}
	if (!flag_n)
		ft_putchar_fd('\n', 1);
	return (0);
}
