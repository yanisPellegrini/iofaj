/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HEERDOC.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ypellegr <ypellegr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 13:52:47 by ypellegr          #+#    #+#             */
/*   Updated: 2026/01/22 14:03:08 by ypellegr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../minishell.h"

int	has_heredoc(char *buffer)
{
	int	i;

	i = 0;
	while (buffer[i])
	{
		if (buffer[i] == '<' && buffer[i + 1] && buffer[i + 1] == '<')
			return (1);
		i++;
	}
	return (0);
}

static int	is_delimiter_quoted(char *delim)
{
	int	i;

	i = 0;
	while (delim[i])
	{
		if (delim[i] == '\'' || delim[i] == '"')
			return (1);
		i++;
	}
	return (0);
}

static char	*strip_delimiter_quotes(char *delim)
{
	char	*result;
	int		i;
	int		j;

	result = malloc(ft_strlen(delim) + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (delim[i])
	{
		if (delim[i] != '\'' && delim[i] != '"')
			result[j++] = delim[i];
		i++;
	}
	result[j] = '\0';
	return (result);
}

static char	*expand_heredoc_vars(char *line, t_env *env)
{
	t_quotes	q;
	char		*res;
	char		*expanded;
	int			j;

	res = malloc(ft_strlen(line) * 100 + 1);
	if (!res)
		return (line);
	q.i = 0;
	q.start = 0;
	q.in_single = 0;
	q.in_double = 0;
	while (line[q.i])
	{
		if (line[q.i] == '$')
		{
			if (expand_exit(line, &q, res))
				continue ;
			expanded = expand_variable(line, &q.i, env, &q);
			j = 0;
			while (expanded && expanded[j])
				res[q.start++] = expanded[j++];
			free(expanded);
		}
		else
			res[q.start++] = line[q.i++];
	}
	res[q.start] = '\0';
	return (res);
}

static char	*switch_line(char *line, char *result)
{
	char	*line_with_newline;
	char	*new_result;

	line_with_newline = ft_strjoin(line, "\n");
	free(line);
	if (!line_with_newline)
	{
		free(result);
		return (NULL);
	}
	new_result = ft_strjoin(result, line_with_newline);
	free(line_with_newline);
	free(result);
	return (new_result);
}

int	tmp_file_do(char *heredoc_content, char *tmpfile)
{
	int	fd;

	fd = open(tmpfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (fd < 0)
		return (-1);
	write(fd, heredoc_content, ft_strlen(heredoc_content));
	close(fd);
	return (0);
}

static void	sig_heredoc(int signal)
{
	(void)signal;
	g_exit = 130;
	write(1, "\n", 1);
	close(STDIN_FILENO);
}

static void	print_eof_warning(char *delim)
{
	write(2, "minishell: warning: here-document delimited by ", 47);
	write(2, "end-of-file (wanted `", 21);
	write(2, delim, ft_strlen(delim));
	write(2, "')\n", 3);
}

static char	*handle_interrupt(char *result, char *delim, int stdin_cpy)
{
	dup2(stdin_cpy, STDIN_FILENO);
	close(stdin_cpy);
	signal(SIGINT, sig_in);
	free(result);
	free(delim);
	return (NULL);
}

static char	*process_line(char *line, char *result, t_env *env, int expand)
{
	if (expand)
		line = expand_heredoc_vars(line, env);
	return (switch_line(line, result));
}

char	*read_heredoc_line(char *delim, t_env *env, int expand_vars)
{
	char	*line;
	char	*result;
	char	*stripped_delim;
	int		stdin_copy;

	stripped_delim = strip_delimiter_quotes(delim);
	if (!stripped_delim)
		return (NULL);
	result = ft_strdup("");
	if (!result)
		return (free(stripped_delim), NULL);
	stdin_copy = dup(STDIN_FILENO);
	signal(SIGINT, sig_heredoc);
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			if (g_exit == 130)
				return (handle_interrupt(result, stripped_delim, stdin_copy));
			print_eof_warning(stripped_delim);
			break ;
		}
		if (ft_strcmp(line, stripped_delim) == 0)
		{
			free(line);
			break ;
		}
		result = process_line(line, result, env, expand_vars);
		if (!result)
		{
			close(stdin_copy);
			signal(SIGINT, sig_in);
			return (free(stripped_delim), NULL);
		}
	}
	close(stdin_copy);
	signal(SIGINT, sig_in);
	free(stripped_delim);
	return (result);
}

void	cleanup_heredoc_files(char **files, int count)
{
	int	i;

	if (!files)
		return ;
	i = 0;
	while (i < count)
	{
		if (files[i])
		{
			unlink(files[i]);
			free(files[i]);
		}
		i++;
	}
	free(files);
}

static int	create_heredoc_file(char *content, char *tmpfile)
{
	if (tmp_file_do(content, tmpfile) < 0)
	{
		free(content);
		return (-1);
	}
	free(content);
	return (0);
}

static int	replace_token_value(t_token *token, char *tmpfile)
{
	free(token->next->value);
	token->next->value = ft_strdup(tmpfile);
	if (!token->next->value)
		return (-1);
	token->type = INPUT;
	return (0);
}

/*
** First pass: collect all HEREDOC tokens into an array
** This is needed because we change token->type to INPUT after processing
*/
static t_token	**collect_heredoc_tokens(t_token *tokens, int count)
{
	t_token	**heredoc_tokens;
	t_token	*current;
	int		idx;

	heredoc_tokens = malloc(sizeof(t_token *) * count);
	if (!heredoc_tokens)
		return (NULL);
	current = tokens;
	idx = 0;
	while (current && idx < count)
	{
		if (current->type == HEREDOC && current->next)
		{
			heredoc_tokens[idx] = current;
			idx++;
		}
		current = current->next;
	}
	return (heredoc_tokens);
}

static int	handle_single_heredoc(t_token *tok, char **files, int idx, t_env *e)
{
	char	*content;
	char	tmpfile[256];
	int		expand;

	expand = !is_delimiter_quoted(tok->next->value);
	content = read_heredoc_line(tok->next->value, e, expand);
	if (!content)
		return (-1);
	snprintf(tmpfile, sizeof(tmpfile), "/tmp/heredoc_%d_%d", getpid(), idx);
	if (create_heredoc_file(content, tmpfile) < 0)
		return (-1);
	files[idx] = ft_strdup(tmpfile);
	if (replace_token_value(tok, tmpfile) < 0)
		return (-1);
	return (0);
}

static int	count_heredocs(t_token *tokens)
{
	int		count;
	t_token	*cur;

	count = 0;
	cur = tokens;
	while (cur)
	{
		if (cur->type == HEREDOC && cur->next)
			count++;
		cur = cur->next;
	}
	return (count);
}

/*
** Process all heredocs
** IMPORTANT: We first collect all heredoc tokens, then process them
** This ensures we read ALL heredocs even though we change type to INPUT
*/
int	process_heredoc(t_token *tokens, t_env *env, char ***files_out)
{
	t_token	**heredoc_tokens;
	char	**files;
	int		count;
	int		idx;

	count = count_heredocs(tokens);
	if (count == 0)
		return (0);
	files = malloc(sizeof(char *) * count);
	if (!files)
		return (-1);
	ft_memset(files, 0, sizeof(char *) * count);
	heredoc_tokens = collect_heredoc_tokens(tokens, count);
	if (!heredoc_tokens)
	{
		free(files);
		return (-1);
	}
	idx = 0;
	while (idx < count)
	{
		if (handle_single_heredoc(heredoc_tokens[idx], files, idx, env) < 0)
		{
			free(heredoc_tokens);
			cleanup_heredoc_files(files, idx);
			return (-1);
		}
		idx++;
	}
	free(heredoc_tokens);
	*files_out = files;
	return (count);
}
