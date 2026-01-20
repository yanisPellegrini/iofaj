/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_quotes.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/30 12:40:29 by ypellegr          #+#    #+#             */
/*   Updated: 2025/11/12 14:12:09 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

void	inits_quotes(t_quotes *q)
{
	q->i = 0;
	q->in_single = 0;
	q->in_double = 0;
}

int	count_elements(char *str, char delimiter)
{
	t_quotes	q;
	int			count;

	count = 0;
	inits_quotes(&q);
	while (str[q.i] == delimiter)
		q.i++;
	while (str[q.i])
	{
		if (str[q.i] == '\'' && !q.in_double)
			q.in_single = !q.in_single;
		else if (str[q.i] == '\"' && !q.in_single)
			q.in_double = !q.in_double;
		else if (str[q.i] == delimiter && !q.in_single && !q.in_double)
		{
			count++;
			while (str[q.i] == delimiter)
				q.i++;
			continue ;
		}
		q.i++;
	}
	if (q.i > 0 && str[q.i - 1] != delimiter)
		count++;
	return (count);
}

void	extract_element(char *str, t_quotes *q, t_env *env)
{
	q->result[q->count] = ft_substr(str, q->start, q->i - q->start);
	q->result[q->count] = quoted_string(q->result[q->count], env);
	q->count++;
	q->start = q->i + 1;
}

void	parse_elements(char *str, t_quotes *q, char delimiter, t_env *env)
{
	while (str[q->i] == delimiter)
		q->i++;
	q->start = q->i;
	while (str[q->i])
	{
		if (str[q->i] == '\'' && !q->in_double)
			q->in_single = !q->in_single;
		else if (str[q->i] == '\"' && !q->in_single)
			q->in_double = !q->in_double;
		else if (str[q->i] == delimiter && !q->in_single && !q->in_double)
		{
			extract_element(str, q, env);
			while (str[q->i] == delimiter)
				q->i++;
			q->start = q->i;
			continue ;
		}
		q->i++;
	}
}

char	**split_with_quotes(char *str, char delimiter, t_env *env)
{
	t_quotes	q;
	int			element_count;
	char		*tmp;

	element_count = count_elements(str, delimiter);
	q.result = malloc(sizeof(char *) * (element_count + 1));
	if (!q.result)
		return (NULL);
	q.start = 0;
	q.count = 0;
	inits_quotes(&q);
	parse_elements(str, &q, delimiter, env);
	{
		tmp = ft_substr(str, q.start, q.i - q.start);
		if (!tmp)
		{
			while (q.count--)
				free(q.result[q.count]);
			free(q.result);
			return (NULL);
		}
		q.result[q.count] = quoted_string(tmp, env);
		free(tmp);
	}
	q.result[q.count + 1] = NULL;
	return (q.result);
}
