/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/06 08:38:00 by elandi            #+#    #+#             */
/*   Updated: 2026/01/20 12:23:50 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	add_token(t_lexer *lexer, t_type type, char *value)
{
	t_token	*tmp;
	t_token	*current;

	tmp = malloc(sizeof(t_token));
	if (!tmp)
		return ;
	tmp->type = type;
	tmp->value = value;
	tmp->next = NULL;
	if (!lexer->prev)
	{
		lexer->prev = tmp;
		lexer->next = tmp;
	}
	else
	{
		current = lexer->prev;
		while (current->next)
			current = current->next;
		current->next = tmp;
		lexer->next = tmp;
	}
}

char	*finalize_word(char *word, int len)
{
	if (word)
		word[len] = '\0';
	return (word);
}

char	*extract_word(t_lexer *lexer)
{
	int		start;
	int		len;
	int		s_quote;
	int		d_quote;
	char	*word;

	start = lexer->pos;
	len = 0;
	s_quote = 0;
	d_quote = 0;
	while (current(lexer) && (s_quote || d_quote || (!isspace(current(lexer))
				&& current(lexer) != '|' && current(lexer) != '>'
				&& current(lexer) != '<')))
	{
		if (current(lexer) == '\'' && !d_quote)
			s_quote = !s_quote;
		else if (current(lexer) == '\"' && !s_quote)
			d_quote = !d_quote;
		len++;
		lexer->pos++;
	}
	word = malloc(len + 1);
	if (word)
		ft_strncpy(word, &lexer->input[start], len);
	return (finalize_word(word, len));
}

char	current(t_lexer *lexer)
{
	return (lexer->input[lexer->pos]);
}

void	tokenize(t_lexer *lexer)
{
	char	*word;

	while (current(lexer))
	{
		if (ft_isspace(current(lexer)))
		{
			lexer->pos++;
			continue ;
		}
		if (add_double_redir(lexer))
			lexer->pos++;
		else if (add_simple_redir(lexer))
			lexer->pos++;
		else if (add_pipe(lexer))
			lexer->pos++;
		else
		{
			word = extract_word(lexer);
			add_token(lexer, WORD, word);
		}
	}
}
