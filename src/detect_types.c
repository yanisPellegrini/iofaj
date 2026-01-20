/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   detect_types.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 08:58:25 by elandi            #+#    #+#             */
/*   Updated: 2026/01/13 13:22:12 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	has_pipe(t_lexer *lexer)
{
	t_token	*token;

	token = lexer->prev;
	while (token)
	{
		if (token->type == PIPE)
			return (1);
		token = token->next;
	}
	return (0);
}

int	has_redirection(t_lexer *lexer)
{
	t_token	*token;

	token = lexer->prev;
	while (token)
	{
		if (token->type == INPUT || token->type == OUTPUT
			|| token->type == APPEND || token->type == HEREDOC)
			return (1);
		token = token->next;
	}
	return (0);
}
