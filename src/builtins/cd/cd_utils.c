/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: estellek <estellek@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/12 13:04:29 by elandi            #+#    #+#             */
/*   Updated: 2026/01/07 16:44:35 by estellek         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

t_env	*ft_getenv(t_shell *shell, char *key)
{
	t_env	*tmp;

	tmp = shell->envp;
	while (tmp)
	{
		if (ft_strcmp(tmp->key, key) == 0)
			return (tmp);
		tmp = tmp->next;
	}
	return (NULL);
}

void	modify_oldpwd(t_shell *shell)
{
	t_env	*tmp;
	char	*pwd;

	tmp = ft_getenv(shell, "OLDPWD");
	if (!tmp)
		return ;
	pwd = getcwd(NULL, 0);
	if (!pwd)
		return ;
	free(tmp->value);
	tmp->value = pwd;
}

void	modify_pwd(t_shell *shell)
{
	t_env	*tmp;
	char	*pwd;

	tmp = ft_getenv(shell, "PWD");
	if (!tmp)
		return ;
	pwd = getcwd(NULL, 0);
	if (!pwd)
		return ;
	free(tmp->value);
	tmp->value = pwd;
}
