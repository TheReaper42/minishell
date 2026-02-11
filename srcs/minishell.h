/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:02:04 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:48:36 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h>

# include <readline/readline.h>
# include <readline/history.h>
# include <stdbool.h>
# include <fcntl.h>
# include <sys/wait.h>
# include <signal.h>
# include <dirent.h>
# include <termios.h>
# include <limits.h>
# include <errno.h>
# include <curses.h>
# include <term.h>

# include "minishell_structs.h"
# include "../libft/libft.h"
# include "builtins/builtins.h"
# include "exec/exec.h"
# include "parsing/parsing.h"
# include "lexer/lexer.h"
# include "expander/expander.h"

# define BLACK "\033[1;30m"
# define RED "\033[1;31m"
# define GREEN "\033[1;32m"
# define YELLOW "\033[1;33m"
# define BLUE "\033[1;34m"
# define MAGENTA "\033[1;35m"
# define CYAN "\033[1;36m"
# define WHITE "\033[1;37m"
# define RCOLOR "\033[1;0m"

# define ECHILD 10

# define WELCOME "Welcome to minihell, the worst interactive shell\n"
# define ERR_HD_DEL_EOF "minishell: warning: here-document at line 1 delimited\
 by end-of-file (wanted `"

// extern t_minishell	g_minishell;
extern int	g_sig;

void	ft_sigquit_handler(int num);
void	ft_sighandler(int num);
void	ft_isignals(t_minishell *minishell, int i);

void	ft_clean(t_minishell *minishell);

#endif