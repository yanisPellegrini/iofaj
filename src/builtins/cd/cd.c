/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elandi <elandi@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/20 10:06:01 by elandi            #+#    #+#             */
/*   Updated: 2026/01/20 12:18:33 by elandi           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../../minishell.h"

int	cd_hyphen(t_shell *shell)
{
	t_env	*tmp;
	char	*oldpwd;

	tmp = ft_getenv(shell, "OLDPWD");
	if (!tmp || !tmp->value)
	{
		write(2, "cd: OLDPWD not set\n", 19);
		return (1);
	}
	oldpwd = ft_strdup(tmp->value);
	if (!oldpwd)
		return (1);
	modify_oldpwd(shell);
	if (chdir(oldpwd) != 0)
	{
		write(2, "minishell: cd: No such file or directory\n", 42);
		free(oldpwd);
		return (1);
	}
	modify_pwd(shell);
	printf("%s\n", oldpwd);
	free(oldpwd);
	g_exit = 0;
	return (0);
}

int	execute_cd(t_shell *shell, char *path)
{
	if (access(path, F_OK) == -1)
	{
		error_exec(" cd: No such file or directory\n", 1, shell->cmd[1]);
		return (1);
	}
	if (access(path, X_OK) == -1)
	{
		error_exec(" cd: Permission denied\n", 1, shell->cmd[1]);
		return (1);
	}
	modify_oldpwd(shell);
	if (chdir(path) != 0)
	{
		error_exec(" cd : No such file or directory\n", 1, shell->cmd[1]);
		return (1);
	}
	modify_pwd(shell);
	g_exit = 0;
	return (0);
}

int	check_cd_args(char **cmd)
{
	struct stat	sb;

	if (cmd[1] && cmd[2])
	{
		error_exec("cd: too many arguments\n", 1, cmd[0]);
		return (1);
	}
	if (cmd[1] && stat(cmd[1], &sb) == 0 && !S_ISDIR(sb.st_mode))
	{
		error_exec("cd: not a directory\n", 1, cmd[1]);
		return (1);
	}
	return (0);
}

char	*get_cd_path(t_shell *shell, char **cmd)
{
	t_env	*tmp;

	if (!cmd[1])
	{
		tmp = ft_getenv(shell, "HOME");
		if (!tmp || !tmp->value)
		{
			write(2, "cd: HOME not set\n", 17);
			return (NULL);
		}
		return (tmp->value);
	}
	else if (ft_strcmp(cmd[1], "-") == 0)
		return (NULL);
	else
		return (cmd[1]);
}

int	cd_builtin(t_shell *shell, char **cmd)
{
	char	*path;
	char	cwd[1024];

	if (check_cd_args(cmd))
		return (1);
	if (cmd[1] && ft_strcmp(cmd[1], "-") == 0)
		return (cd_hyphen(shell));
	path = get_cd_path(shell, cmd);
	if (!path)
		return (1);
	if (getcwd(cwd, 1024) == NULL && path[0] != '/')
		write(2, "minishell: cd: No such file or directory\n", 42);
	return (execute_cd(shell, path));
}
