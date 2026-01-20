/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utilis.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ypellegr <ypellegr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 12:22:26 by ypellegr          #+#    #+#             */
/*   Updated: 2026/01/20 12:23:04 by ypellegr         ###   ########.fr       */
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
	char	*tmp;

	tmp = ft_strjoin(result, "\n");
	free(result);
	if (!tmp)
	{
		free(line);
		return (NULL);
	}
	result = ft_strjoin(tmp, line);
	free(tmp);
	free(line);
	return (result);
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

