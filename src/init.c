/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 22:12:21 by estellek          #+#    #+#             */
/*   Updated: 2026/01/08 11:07:46 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	init_shell(t_shell *shell, char **env)
{
	shell->envp = NULL;
	shell->username = NULL;
	shell->cmd_path = NULL;
	shell->cmd = NULL;
	shell->is_tty = isatty(0);
	if (!getenv("USER"))
	{
		shell->username = ft_strdup("minishell");
		init_env(env, shell);
	}
	else
	{
		shell->envp = create_env(env);
		shell->username = ft_strdup(getenv("USER"));
		shell->cmd_path = ft_split(get_path(env), ':');
	}
}

char	*get_path(char **env)
{
	int	i;

	i = 0;
	while (env[i])
	{
		if (ft_strncmp(env[i], "PATH=", 5) == 0)
			return (env[i] + 5);
		i++;
	}
	return (NULL);
}

void	init_env(char **env, t_shell *shell)
{
	char	cwd[4096];

	(void)env;
	(void)shell;
	getcwd(cwd, sizeof(cwd));
}

t_lexer	*init_lexer(char *buffer)
{
	t_lexer	*lex;

	lex = malloc(sizeof(t_lexer));
	if (!lex)
		return (NULL);
	lex->input = buffer;
	lex->pos = 0;
	lex->prev = NULL;
	lex->next = NULL;
	return (lex);
}
