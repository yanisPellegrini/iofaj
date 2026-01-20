/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quotes.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 10:12:58 by elandi            #+#    #+#             */
/*   Updated: 2026/01/13 12:58:54 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	check_quotes(char *buffer)
{
	int	s_quote;
	int	d_quote;

	s_quote = 0;
	d_quote = 0;
	while (*buffer)
	{
		if (*buffer == '\'')
			s_quote++;
		else if (*buffer == '\"')
			d_quote++;
		buffer++;
	}
	return (0);
}

void	skip_variable_name(char *str, int *i)
{
	while (str[*i] && (str[*i] == '_' || (str[*i] >= 'a' && str[*i] <= 'z')
			|| (str[*i] >= 'A' && str[*i] <= 'Z') || (str[*i] >= '0'
				&& str[*i] <= '9')))
		(*i)++;
}

char	*expand_variable(char *str, int *i, t_env *env, t_quotes *q)
{
	t_env	*current;

	(*i)++;
	q->expstart = *i;
	skip_variable_name(str, i);
	q->explen = *i - q->expstart;
	if (q->explen == 0)
		return (ft_strdup("$"));
	q->var_name = ft_substr(str, q->expstart, q->explen);
	if (!q->var_name)
		return (ft_strdup(""));
	current = env;
	while (current)
	{
		if (ft_strcmp(current->key, q->var_name) == 0)
		{
			free(q->var_name);
			return (ft_strdup(current->value));
		}
		current = current->next;
	}
	free(q->var_name);
	return (ft_strdup(""));
}

void	check_and_expand(char *str, t_quotes *q, char *res, t_env *env)
{
	char	*expanded;
	int		j;

	if (str[q->i] == '$' && !q->in_single)
	{
		if (expand_exit(str, q, res))
			return ;
		expanded = expand_variable(str, &q->i, env, q);
		if (expanded)
		{
			j = 0;
			while (expanded[j])
				res[q->start++] = expanded[j++];
			free(expanded);
		}
	}
	else
		res[q->start++] = str[q->i++];
}

char	*quoted_string(char *str, t_env *env)
{
	char		*res;
	t_quotes	q;

	res = malloc(ft_strlen(str) * 100 + 1);
	inits_quotes(&q);
	q.start = 0;
	while (str[q.i])
	{
		if (str[q.i] == '\'' && !q.in_double)
		{
			q.in_single = !q.in_single;
			q.i++;
			continue ;
		}
		else if (str[q.i] == '\"' && !q.in_single)
		{
			q.in_double = !q.in_double;
			q.i++;
			continue ;
		}
		check_and_expand(str, &q, res, env);
	}
	res[q.start] = '\0';
	return (res);
}
