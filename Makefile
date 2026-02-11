NAME		= minishell

LIBFT		= libft.a
LIBFT_PATH	= "libft"

CC			= cc

CFLAGS		= -Wall -Werror -Wextra -ggdb

BUILTINS	=	srcs/builtins/env.c 		\
				srcs/builtins/echo.c 		\
				srcs/builtins/cd.c			\
				srcs/builtins/pwd.c			\
				srcs/builtins/export.c		\
				srcs/builtins/unset.c		\
				srcs/builtins/exit.c		\
				srcs/builtins/env_utils.c	\

CLEAN	=	srcs/clean/clean_ms.c

EXEC		=	srcs/exec/err_msg.c			\
				srcs/exec/exec_builtin.c	\
				srcs/exec/exec_redirect.c	\
				srcs/exec/exec_utils.c		\
				srcs/exec/exec.c			\
				srcs/exec/exist_check.c		\
				srcs/exec/exec_simple_cmd.c \
				srcs/exec/get_path.c		\
				srcs/exec/init_tree.c		\

EXPANDER	=	srcs/expander/asterisker.c			\
				srcs/expander/clean_empty_strs.c	\
				srcs/expander/expand_utils.c		\
				srcs/expander/expand.c				\
				srcs/expander/expander_split.c		\
				srcs/expander/globber_utils.c		\
				srcs/expander/globber.c				\
				srcs/expander/strip_quotes.c		\
				srcs/expander/heredoc_expander.c	\

PARSING		=	srcs/parsing/parser_clear.c		\
				srcs/parsing/parser_err.c		\
				srcs/parsing/parser_helpers.c	\
				srcs/parsing/parser_nodes.c		\
				srcs/parsing/parser_utils.c		\
				srcs/parsing/parser.c			\

LEXER		=	srcs/lexer/lexer_appenders.c	\
				srcs/lexer/lexer_handlers.c	\
				srcs/lexer/lexer_lst.c			\
				srcs/lexer/lexer_utils.c		\
				srcs/lexer/lexer.c				\

SRCS		=	$(BUILTINS)\
				$(CLEAN)\
				$(EXEC)\
				$(EXPANDER)\
				$(PARSING)\
				$(LEXER)\
				srcs/main.c srcs/main_signals.c

OBJS		:=	$(SRCS:.c=.o)

%.o: %.c
	@$(CC) $(CFLAGS) -c $< -o $@ -Iinclude

all: $(NAME)

$(LIBFT):
	@make -C $(LIBFT_PATH)

$(NAME): $(LIBFT) $(OBJS)
	@$(CC) -o $(NAME) $(OBJS) -L$(LIBFT_PATH) -lft -lreadline -lcurses

clean:
	@make clean -C $(LIBFT_PATH)
	@rm -f $(OBJS)

fclean: clean
	@make fclean -C $(LIBFT_PATH)
	@rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re