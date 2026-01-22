/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_handler.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: estellek <estellek@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/20 08:31:59 by elandi            #+#    #+#             */
/*   Updated: 2026/01/21 22:19:20 by estellek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	sig_in(int signal)
{
	(void)signal;
	g_exit = 130;
	printf("\n");
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
}

void	sig_child(int signal)
{
	(void)signal;
	g_exit = 130;
	printf("\n");
}

void	signal_exec(void)
{
	signal(SIGINT, sig_child);
	signal(SIGQUIT, sig_child);
}

void	signal_interactive(void)
{
	signal(SIGINT, sig_in);
	signal(SIGQUIT, SIG_IGN);
}
