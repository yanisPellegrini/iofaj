/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/11 15:34:35 by estellek          #+#    #+#             */
/*   Updated: 2026/01/15 11:40:55 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int		g_exit = 0;

char	*get_prompt(t_shell *shell)
{
	char	*prompt;

	if (shell->username)
	{
		prompt = malloc(ft_strlen(shell->username) + ft_strlen(PINK)
				+ ft_strlen(" $> ") + ft_strlen(RESET_COLOR) + 1);
		if (!prompt)
			return (NULL);
		ft_strcpy(prompt, PINK);
		ft_strcat(prompt, shell->username);
		ft_strcat(prompt, " $> ");
		ft_strcat(prompt, RESET_COLOR);
		return (prompt);
	}
	else
		return (ft_strdup("$> "));
}

int	loop(t_shell *shell, char **env)
{
	char	*buffer;
	t_lexer	*lexer;
	char	*prompt;

	prompt = get_prompt(shell);
	while (1)
	{
		buffer = readline(prompt);
		if (!buffer)
		{
			printf("exit\n");
			break ;
		}
		if (buffer[0] == '\0')
			continue ;
		add_history(buffer);
		lexer = init_lexer(buffer);
		tokenize(lexer);
		parse(shell, lexer, env);
		free_lexer(lexer);
	}
	free(buffer);
	free(prompt);
	return (0);
}

int	main(int argc, char **argv, char **env)
{
	t_shell	shell;

	(void)argv;
	if (argc != 1)
	{
		write(2, "No arguments accepted\n", 22);
		return (1);
	}
	init_shell(&shell, env);
	signal(SIGINT, sig_in);
	signal(SIGQUIT, SIG_IGN);
	loop(&shell, env);
	cleanup_shell(&shell);
	if (shell.is_tty)
		rl_clear_history();
	return (g_exit);
}
