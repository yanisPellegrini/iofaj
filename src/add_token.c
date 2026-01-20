/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_token.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:29:59 by elandi            #+#    #+#             */
/*   Updated: 2026/01/13 09:00:45 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	add_double_redir(t_lexer *lexer)
{
	char	first;
	char	second;

	first = current(lexer);
	second = lexer->input[lexer->pos + 1];
	if (first == '>' && second == '>')
	{
		add_token(lexer, APPEND, ft_strdup(">>"));
		lexer->pos++;
		return (1);
	}
	else if (first == '<' && second == '<')
	{
		add_token(lexer, HEREDOC, ft_strdup("<<"));
		lexer->pos++;
		return (1);
	}
	return (0);
}

int	add_simple_redir(t_lexer *lexer)
{
	char	c;

	c = current(lexer);
	if (c == '>')
	{
		add_token(lexer, OUTPUT, ft_strdup(">"));
		return (1);
	}
	else if (c == '<')
	{
		add_token(lexer, INPUT, ft_strdup("<"));
		return (1);
	}
	return (0);
}

int	add_pipe(t_lexer *lexer)
{
	if (current(lexer) == '|')
	{
		add_token(lexer, PIPE, ft_strdup("|"));
		return (1);
	}
	return (0);
}
