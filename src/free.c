/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 16:50:59 by estellek          #+#    #+#             */
/*   Updated: 2026/01/22 10:01:27 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	free_lexer(t_lexer *lexer, t_shell *shell)
{
	t_token	*current;
	t_token	*next;

	if (!lexer)
		return ;
	current = lexer->prev;
	while (current)
	{
		next = current->next;
		free(current->value);
		free(current);
		current = next;
	}
	free(lexer->input);
	free(lexer);
	if (shell->cmd)
	{
		free_split(shell->cmd);
		shell->cmd = NULL;
	}
}

void	free_split(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
		free(tab[i++]);
	free(tab);
}

void	cleanup_env(t_env **env)
{
	t_env	*tmp;
	t_env	*next;

	if (!env || !*env)
		return ;
	tmp = *env;
	while (tmp)
	{
		next = tmp->next;
		free(tmp->key);
		free(tmp->value);
		free(tmp);
		tmp = next;
	}
	*env = NULL;
}

void	cleanup_shell(t_shell *shell)
{
	if (!shell)
		return ;
	if (shell->envp)
		cleanup_env(&shell->envp);
	if (shell->username)
	{
		free(shell->username);
		shell->username = NULL;
	}
}

void	free_node(t_env *node)
{
	if (node)
	{
		free(node->key);
		free(node->value);
		free(node);
	}
}
