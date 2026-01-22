/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins_handling.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 14:29:22 by elandi            #+#    #+#             */
/*   Updated: 2026/01/20 12:22:24 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	is_builtin(t_shell *shell)
{
	if (!shell->cmd || !shell->cmd[0])
		return (0);
	if (!ft_strcmp(shell->cmd[0], "exit") || !ft_strcmp(shell->cmd[0], "env")
		|| !ft_strcmp(shell->cmd[0], "cd") || !ft_strcmp(shell->cmd[0], "pwd")
		|| !ft_strcmp(shell->cmd[0], "unset") || !ft_strcmp(shell->cmd[0],
			"export") || !ft_strcmp(shell->cmd[0], "echo"))
		return (1);
	return (0);
}

void	get_cmd(t_shell *shell, t_lexer *lexer)
{
	t_token	*token;

	if (!lexer || !lexer->prev)
		return ;
	token = lexer->prev;
	while (token && token->type != WORD)
		token = token->next;
	if (!token || !token->value)
		return ;
	if (!shell->cmd)
	{
		shell->cmd = list_to_array(token);
		if (!shell->cmd)
			return ;
	}
}

int	handle_builtins(t_shell *shell, char **env, t_lexer *lexer)
{
	get_cmd(shell, lexer);
	if (!shell->cmd || !shell->cmd[0])
		return (0);
	if (ft_strcmp(shell->cmd[0], "echo") == 0)
		return (ft_echo(shell));
	else if (ft_strcmp(shell->cmd[0], "pwd") == 0)
		return (ft_pwd(shell));
	else if (ft_strcmp(shell->cmd[0], "env") == 0)
		return (print_env(shell));
	else if (ft_strcmp(shell->cmd[0], "cd") == 0)
		return (cd_builtin(shell, shell->cmd));
	else if (ft_strcmp(shell->cmd[0], "export") == 0)
		return (ft_export(shell));
	else if (ft_strcmp(shell->cmd[0], "unset") == 0)
		return (ft_unset(shell, shell->cmd[1]));
	else if (ft_strcmp(shell->cmd[0], "exit") == 0)
		return (ft_exit(shell));
	else
		path_handling(shell, env);
	return (0);
}
