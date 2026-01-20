/* DEBUG VERSION - Temporary for debugging */
/* Replace your heredoc.c with this to see what's happening */

#include "../../minishell.h"

static int create_heredocfile(char *content, char *tmpfile)
{
	if (tmp_file_do(content, tmpfile) < 0)
	{
		free(content);
		return (-1);
	}
	free(content);
	return (0);
}

static int change_token(t_token *token, char *tmpfile)
{
	free(token->next->value);
	token->next->value = ft_strdup(tmpfile);
	if (!token->next->value)
		return (-1);
	token->type = INPUT;
	return (0);
}

char	*read_heredoc_line(char *delim)
{
	char	*line;
	char	*result;
	int		line_num;

	line_num = 0;
	result = ft_strdup("");
	while (1)
	{
		line = readline("< ");
		line_num++;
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

int	process_heredoc(t_token *tokens)
{
	t_token	*current;
	char	*heredoc_content;
	char	tmpfile[256];
	int		heredoc_count;

	current = tokens;
	heredoc_count = 0;
	while (current)
	{
		if (current->type == HEREDOC && current->next)
		{
			printf("DEBUG: Processing heredoc with delimiter token: '%s'\n",
				current->next->value);
			heredoc_content = read_heredoc_line(current->next->value);
			if (!heredoc_content)
				return (-1);
			snprintf(tmpfile, sizeof(tmpfile), "/tmp/heredoc_%d_%d", getpid(),
				heredoc_count);
			if (tmp_file_do(heredoc_content, tmpfile) < 0)
			{
				free(heredoc_content);
				return (-1);
			}
			free(heredoc_content);
			if (change_token(current, tmpfile) < 0)
				return (-1);
			heredoc_count++;
		}
		current = current->next;
	}
	return (heredoc_count);
}
