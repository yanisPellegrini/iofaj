/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ypellegr <ypellegr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 13:52:47 by ypellegr          #+#    #+#             */
/*   Updated: 2026/01/22 12:52:22 by ypellegr         ###   ########.fr       */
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

char	*read_heredoc_line(char *delim)
{
	char	*line;
	char	*result;

	result = ft_strdup("");
	if (!result)
		return (NULL);
	while (1)
	{
		line = readline("< ");
		if (!line)
		{
			free(result);
			return (NULL);
		}
		if (ft_strcmp(line, delim) == 0)
		{
			free(line);
			break ;
		}
		result = switch_line(line, result);
		if (!result)
			return (NULL);
	}
	return (result);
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

static int	handle_single_heredoc(t_token *current, int heredoc_count)
{
	char	*heredoc_content;
	char	tmpfile[256];

	heredoc_content = read_heredoc_line(current->next->value);
	if (!heredoc_content)
		return (-1);
	snprintf(tmpfile, sizeof(tmpfile), "/tmp/heredoc_%d_%d",
		getpid(), heredoc_count);
	if (create_heredoc_file(heredoc_content, tmpfile) < 0)
		return (-1);
	if (replace_token_value(current, tmpfile) < 0)
		return (-1);
	return (0);
}

int	process_heredoc(t_token *tokens)
{
	t_token	*current;
	int		heredoc_count;

	current = tokens;
	heredoc_count = 0;
	while (current)
	{
		if (current->type == HEREDOC && current->next)
		{
			if (handle_single_heredoc(current, heredoc_count) < 0)
				return (-1);
			heredoc_count++;
		}
		current = current->next;
	}
	return (heredoc_count);
}

