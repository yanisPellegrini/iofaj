/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/16 23:38:05 by estellek          #+#    #+#             */
/*   Updated: 2026/01/20 12:31:51 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	ft_pwd(t_shell *shell)
{
	char	cwd[4096];
	t_env	*pwd;

	if (getcwd(cwd, 4096) == NULL)
	{
		pwd = ft_getenv(shell, "PWD");
		if (pwd)
			printf("%s\n", pwd->value);
		else
		{
			write(2, "pwd: error\n", 11);
			return (1);
		}
	}
	else
		printf("%s\n", cwd);
	g_exit = 0;
	return (0);
}
