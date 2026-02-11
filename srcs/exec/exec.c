/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/02 10:07:28 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/02 11:41:33 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

static void	ft_exec_pipe_child(t_minishell *minishell,
		t_node *node, int pfds[2], t_ast_direction direction)
{
	if (direction == TD_LEFT)
	{
		close(pfds[0]);
		dup2(pfds[1], STDOUT_FILENO);
		signal(SIGQUIT, &ft_sigquit_handler);
		close(pfds[1]);
		exenode(minishell, node->left, true);
	}
	else
	{
		signal(SIGINT, &ft_sighandler);
		close(pfds[1]);
		dup2(pfds[0], STDIN_FILENO);
		close(pfds[0]);
		exenode(minishell, node->right, true);
	}
	(exit(g_sig));
}

int	ft_get_exit_status(int status)
{
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (WEXITSTATUS(status));
}

static	int	ft_exec_pipeline(t_minishell *minishell, t_node *tree)
{
	int	pfds[2];
	int	pid_l;
	int	pid_r;

	pipe(pfds);
	pid_l = fork();
	if (pid_l == 0)
	{
		signal(SIGINT, &ft_sighandler);
		ft_exec_pipe_child(minishell, tree, pfds, TD_LEFT);
	}
	pid_r = fork();
	if (pid_r == 0)
	{
		signal(SIGINT, &ft_sighandler);
		ft_exec_pipe_child(minishell, tree, pfds, TD_RIGHT);
	}
	close(pfds[0]);
	close(pfds[1]);
	signal(SIGINT, &ft_sighandler);
	waitpid(pid_l, &g_sig, 0);
	waitpid(pid_r, &g_sig, 0);
	return (ft_get_exit_status(g_sig));
}

int	exenode(t_minishell *minishell, t_node *tree, bool piped)
{
	if (!tree)
		return (1);
	if (tree->type == N_PIPE)
		return (ft_exec_pipeline(minishell, tree));
	else if (tree->type == N_AND)
	{
		g_sig = exenode(minishell, tree->left, false);
		if (g_sig == ENO_SUCCESS)
			return (exenode(minishell, tree->right, false));
		return (g_sig);
	}
	else if (tree->type == N_OR)
	{
		g_sig = exenode(minishell, tree->left, false);
		if (g_sig == ENO_SUCCESS)
			return (g_sig);
		return (exenode(minishell, tree->right, false));
	}
	else
		return (exeonecmd(minishell, tree, piped));
}
