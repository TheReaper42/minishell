/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_signals.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 12:16:34 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/02 11:18:40 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	ft_sighandler(int num)
{
	(void)num;
	g_sig = 130;
	write(1, "\n", 1);
	rl_on_new_line();
	g_sig = 130;
}

void	ft_signal_ctrl_c(int numsig)
{
	if (numsig == SIGINT)
	{
		if (isatty(fileno(stdin)))
		{
			g_sig = 130;
			ft_putstr_fd("\n", 1);
			if (rl_line_buffer[0] != '\0')
				rl_replace_line("", 0);
			rl_on_new_line();
			rl_redisplay();
		}
		else if (!isatty(fileno(stdin)))
		{
			g_sig = 130;
			close(STDIN_FILENO);
		}
		else
		{
			rl_on_new_line();
			write(STDOUT_FILENO, "\n", 1);
			g_sig = 130;
		}
	}
	return ;
}

void	ft_sigquit_handler(int num)
{
	(void)num;
	if (isatty(fileno(stdin)))
	{
		g_sig = 131;
		ft_putstr_fd("Quit (core dumped)\n", 2);
		if (rl_line_buffer[0] != '\0')
			rl_on_new_line();
		g_sig = 131;
	}
	g_sig = 131;
}

void	ft_isignals(t_minishell *minishell, int i)
{
	minishell->ecode = 0;
	if (i == 1)
	{
		signal(SIGINT, ft_signal_ctrl_c);
		signal(SIGQUIT, SIG_IGN);
	}
	if (i == 2)
	{
		signal(SIGQUIT, ft_sigquit_handler);
		signal(SIGINT, ft_sighandler);
	}
}
