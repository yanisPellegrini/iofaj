/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ypellegr <ypellegr@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/08 08:50:57 by elandi            #+#    #+#             */
/*   Updated: 2026/01/22 12:57:53 by ypellegr         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include "libft/libft.h"
# include <curses.h>
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/ioctl.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <termios.h>
# include <unistd.h>

extern int			g_exit;

# define PINK "\001\033[1;35m\002"
# define RESET_COLOR "\001\033[0m\002"

typedef enum e_type
{
	WORD,
	OUTPUT,
	INPUT,
	HEREDOC,
	APPEND,
	PIPE,
}					t_type;

typedef struct s_redir
{
	t_type			type;
	char			*file;
	int				fd;
}					t_redir;

typedef struct s_token
{
	t_type			type;
	char			*value;
	struct s_token	*next;
}					t_token;

typedef struct s_lexer
{
	char			*input;
	int				pos;
	t_token			*prev;
	t_token			*next;
}					t_lexer;

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}					t_env;

typedef struct quotes
{
	char			**result;
	int				count;
	int				i;
	int				start;
	int				in_single;
	int				in_double;
	int				expstart;
	int				explen;
	char			*var_name;

}					t_quotes;

typedef struct s_shell
{
	char			**cmd;
	char			*username;
	char			*prompt;
	t_env			*envp;
	t_lexer			*lexer;
}					t_shell;

typedef struct s_pipe
{
	t_lexer			*lexers;
	char			**cmd;
	int				count;
}					t_pipe;

/*
** env
*/
char				*get_path(t_env *env);
t_env				*create_env(char **env);
void				init_env(void);
void				init_shell(t_shell *shell, char **env);
void				sort_env(t_env **env);
int					print_env(t_shell *shell);

/*
** signal
*/
void				sig_in(int signal);
void				signal_exec(void);
void				signal_interactive(void);
/*
** builtins
*/
int					is_builtin(t_shell *shell);
int					handle_builtins(t_shell *shell, char **env, t_lexer *lexer);
int					ft_exit(t_shell *shell);
int					cd_builtin(t_shell *shell, char **cmd);
void				modify_pwd(t_shell *shell);
void				modify_oldpwd(t_shell *shell);
t_env				*ft_getenv(t_shell *shell, char *key);
int					ft_pwd(t_shell *shell);
int					ft_unset(t_shell *shell, char *cmd);
int					ft_echo(t_shell *shell);
int					ft_export(t_shell *shell);
void				ft_set(t_env **env_copy, char *key);
void				sort_env(t_env **env);
char				**env_to_array(t_env *env);
void				print_export(char **env_array);
char				*join(t_env *current);

/*
** cleanup
*/
void				free_split(char **tab);
void				free_lexer(t_lexer *lexer, t_shell *shell);
void				cleanup_env(t_env **env);
void				free_node(t_env *node);
/*
** quotes
*/
int					check_quotes(char *buffer);
char				**split_with_quotes(char *str, char delimiter, t_env *env);
char				*process_quoted_string(char *str, t_env *env);
char				*quoted_string(char *str, t_env *env);
void				inits_quotes(t_quotes *q);
char				*expand_variable(char *str, int *i, t_env *env,
						t_quotes *q);

/*
** heredoc
*/
int		has_heredoc(char *buffer);
int		tmp_file_do(char *heredoc_content, char *tmpfile);
char	*read_heredoc_line(char *delim, t_env *env, int expand_vars);
int		process_heredoc(t_token *tokens, t_env *env, char ***files_out);
void	cleanup_heredoc_files(char **files, int count);

/*
** pipes
*/
int					count_pipes(char *buffer);
int					add_pipe(t_lexer *lexer);
void				free_pipes(t_lexer *lexers, int count);
void				close_pipes(int count, int fd[count][2]);
int					count_cmds(char **cmd);
int					has_pipe(t_lexer *lexer);
void				handle_pipes(t_lexer *lexer, char **env, t_shell *shell,
						int count);
t_lexer				*ft_split_pipes(t_lexer *lexer, int count);

/*
 ** execution
 */
void				path_handling(t_shell *shell, char **env);
int					is_dir(char *path);
void				error_execution(char *path);
void				build_path(t_shell *shell, char **env);
void				error(char *cmd, char *msg, int exit_code);
int					expand_exit(char *str, t_quotes *q, char *res);
void				error_exec(char *msg, int exit, char *cmd);

/*
** cleanup
*/
void				cleanup_shell(t_shell *shell);

/*
** utils list
*/
int					lst_size(t_env *env);
char				**list_to_array(t_token *tokens);
int					count_commands(t_token *tokens);

/*
** redirections
*/
int					has_redirection(t_lexer *lexer);
int					add_double_redir(t_lexer *lexer);
int					add_simple_redir(t_lexer *lexer);
void				handle_redirections(t_shell *shell, char **env,
						t_lexer *lexer);
int					open_input(char *file, int *fd_stdin);
int					open_output(char *file, int *fd_stdout, t_type type);
int					set_redirections(t_lexer *lexer, int *fd_stdin,
						int *fd_stdout);
void				do_redirections(int fd_stdin, int fd_stdout);
void				get_cmd(t_shell *shell, t_lexer *lexer);
int					dispatch_redirections(t_token *token, int *fd_stdin,
						int *fd_stdout);
/*
** lexer
*/
t_lexer				*init_lexer(char *buffer);
void				tokenize(t_lexer *lexer);
void				add_token(t_lexer *lexer, t_type type, char *value);
void				parse(t_shell *shell, t_lexer *lexer, char **env);
char				current(t_lexer *lexer);

char				**split_by_pipes(t_token *tokens, int pipe_count);
char				*tokens_to_single_cmd(t_token *start, t_token *end);
char				**tokens_to_cmd(t_token *tokens);
#endif
