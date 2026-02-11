/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_tree.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 11:38:43 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/02 09:53:26 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

	// ft_clean(minishell);
static void	ft_heredoc_sigint_handler(int signum)
{
	if (signum == SIGINT)
	{
		g_sig = -1;
		exit(130);
	}
}

void	ft_heredoc(t_minishell *minishell, t_io_node *io, int p[2], char *line)
{
	char	*quotes;

	signal((quotes = io->value, SIGINT), &ft_heredoc_sigint_handler);
	while (*quotes && *quotes != '"' && *quotes != '\'')
		quotes++;
	while (1)
	{
		line = readline("> ");
		if (!line)
		{
			ft_putstr_fd(ERR_HD_DEL_EOF, 2);
			ft_putstr_fd("\')\n", (ft_putstr_fd(io->value, 2), 2));
			break ;
		}
		if (ft_is_delimiter(io->value, line))
		{
			ft_putstr_fd("\n", 1);
			break ;
		}
		if (!*quotes)
			ft_heredoc_expander(minishell, line, p[1]);
		else
			free((ft_putstr_fd(line, p[1]), ft_putstr_fd("\n", p[1]), line));
	}
	exit((ft_clean((close((close(p[0]), p[1])), minishell)), 0));
}

static bool	ft_leave_leaf(t_minishell *minishell, int p[2], int *pid)
{
	int	status;

	(void)minishell;
	waitpid(*pid, &status, 0);
	close(p[1]);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		g_sig = 130;
		return (true);
	}
	return (false);
}

static void	ft_init_leaf(t_minishell *minishell, t_node *node)
{
	t_io_node	*io;
	int			p[2];
	int			pid;

	if (node->args)
		node->expanded_args = ft_expand(minishell, node->args);
	io = node->io_list;
	while (io)
	{
		if (io->type == IO_HEREDOC)
		{
			pipe(p);
			pid = (fork());
			if (!pid)
				ft_heredoc(minishell, io, p, NULL);
			if (ft_leave_leaf(minishell, p, &pid))
				return ;
			io->here_doc = p[0];
		}
		else
			io->expanded_value = ft_expand(minishell, io->value);
		io = io->next;
	}
}

void	ft_init_tree(t_minishell *minishell, t_node *node)
{
	if (!node)
		return ;
	if (node->type == N_PIPE
		|| node->type == N_AND || node->type == N_OR)
	{
		if (node->left)
			ft_init_tree(minishell, node -> left);
		if (node->right)
			ft_init_tree(minishell, node -> right);
	}
	else if (node->type != N_PIPE)
		ft_init_leaf(minishell, node);
}
