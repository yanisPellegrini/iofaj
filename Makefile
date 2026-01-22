NAME           	= minishell

SRCS            =  src/main.c \
				  src/signal_handler.c \
				  src/free.c \
				  src/init.c \
				  src/quotes/split_quotes.c \
				  src/quotes/quotes.c \
				  src/builtins/env/env.c \
				  src/builtins/env/get_env.c \
				  src/builtins/cd/cd.c \
				  src/builtins/cd/cd_utils.c \
				  src/builtins/pwd.c \
				  src/builtins/export.c \
				  src/builtins/unset.c \
				  src/builtins/set.c \
				  src/builtins/builtins_handling.c \
				  src/builtins/exit.c  \
				  src/builtins/echo.c \
				  src/pipes/pipes_handling.c \
				  src/pipes/count_pipes.c \
				  src/execution/exec.c \
				  src/execution/error_exec.c \
				  src/add_token.c \
				  src/redirections/handle_redirections.c \
				  src/redirections/HEERDOC.c \
				  src/redirections/open_redirections.c \
				  src/utils_list.c \
				  src/lexer.c \
				  src/parser.c \
				  src/detect_types.c

OBJ            = $(SRCS:.c=.o)

CFLAGS          =  -Wextra -Wall -Werror -I .

LIBFT       = libft/libft.a
LIBFT_INC   = libft

all:            $(NAME)

$(NAME): 		$(LIBFT) $(OBJ)
				 gcc -o $(NAME) $(OBJ) $(LIBFT) -lreadline

$(LIBFT):
	 $(MAKE) -C libft

%.o: %.c minishell.h
		gcc $(CFLAGS) -c $< -o $@

clean:
				rm -f $(OBJ)
				$(MAKE) -C libft clean

fclean:         clean
				rm -f $(NAME)
				$(MAKE) -C libft fclean

re:             fclean all
