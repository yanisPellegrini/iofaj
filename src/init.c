/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 22:12:21 by estellek          #+#    #+#             */
/*   Updated: 2026/01/22 10:01:08 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	lst_size(t_env *env)
{
	int	i;

	i = 0;
	while (env)
	{
		i++;
		env = env->next;
	}
	return (i);
}

void	init_shell(t_shell *shell, char **env)
{
	shell->envp = NULL;
	shell->username = NULL;
	shell->cmd = NULL;
	shell->lexer = NULL;
	shell->prompt = NULL;
	if (!getenv("USER"))
	{
		shell->username = ft_strdup("minishell");
		init_env();
	}
	else
	{
		shell->envp = create_env(env);
		shell->username = ft_strdup(getenv("USER"));
	}
}

char	*get_path(t_env *env)
{
	t_env	*tmp;

	tmp = env;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, "PATH") == 0)
			return (tmp->value);
		tmp = tmp->next;
	}
	return (NULL);
}

void	init_env(void)
{
	char	cwd[4096];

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
