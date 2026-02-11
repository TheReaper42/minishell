/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_simple_cmd.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/02 10:23:54 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/02 11:40:51 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

int	ft_check_redirection(t_node *node)
{
	t_io_node	*tmp_io;
	int			tmp_status;

	tmp_io = node->io_list;
	tmp_status = ENO_SUCCESS;
	while (tmp_io)
	{
		if (tmp_io->type == IO_OUT
			&& ft_out(tmp_io, &tmp_status) != ENO_SUCCESS)
			return (tmp_status);
		else if (tmp_io->type == IO_IN
			&& ft_in(tmp_io, &tmp_status) != ENO_SUCCESS)
			return (tmp_status);
		else if (tmp_io->type == IO_APPEND
			&& ft_append(tmp_io, &tmp_status) != ENO_SUCCESS)
			return (tmp_status);
		else if (tmp_io->type == IO_HEREDOC)
			(dup2(tmp_io->here_doc, 0), close(tmp_io->here_doc));
		tmp_io = tmp_io->next;
	}
	if (tmp_status != ENO_SUCCESS)
		return (tmp_status);
	return (ENO_SUCCESS);
}

	// if (piped)
		// return ;

void	rstds(t_minishell *minishell, bool piped, int *in)
{
	(void)minishell;
	(void)piped;
	dup2(in[0], STDIN_FILENO);
	dup2(in[1], STDOUT_FILENO);
	close(in[0]);
	close(in[1]);
}

// int	ft_wait_for_child(pid_t lpid)
// {
// 	int	nl;
// 	int	stat;
// 	int	pid;
// 	int	code;

// 	nl = 0;
// 	while (1)
// 	{
// 		pid = wait(&stat);
// 		if (pid == -1)
// 			break ;
// 		// if (WIFSIGNALED(stat) && WTERMSIG(stat) + 128 == 128
// 		// 	+ SIGINT && !nl && ++nl)
// 			// write(2, "\n", 1);
// 		if (pid != lpid)
// 			continue ;
// 		if (WIFEXITED(stat))
// 			code = WEXITSTATUS(stat);
// 		else
// 		{
// 			code = 128 + WTERMSIG(stat);
// 			if (code == 131)
// 				write(2, "Quit (core dumped)\n", 20);
// 		}
// 		g_sig = code;
// 	}
// 	return (g_sig);
// }

int	ft_wait_for_child(pid_t pid)
{
	int	tmp_status;

	waitpid(pid, &tmp_status, WUNTRACED);
	while (!WIFEXITED(tmp_status) && !WIFSIGNALED(tmp_status))
	{
		waitpid(pid, &tmp_status, WUNTRACED);
	}
	return (WEXITSTATUS(tmp_status));
}

// (close((close(m->stdin), m->stdout)), 
// ft_clean(m)

static int	ft_exec_child(t_minishell *m, t_node *node, int *in, bool piped)
{
	t_path	ps;
	int		fpid;
	int		stat;

	stat = 0;
	fpid = fork();
	if (!fpid)
	{
		ps = ft_get_path(m, (node -> expanded_args)[0]);
		if (ps.err.no != ENO_SUCCESS)
			(exit(ft_err_msg(ps.err)));
		if (execve(ps.path, node->expanded_args, m->environ) == -1)
			(printf("%s %s\n", ps.path, strerror(errno)),
				g_sig = 126, ft_clean(m), exit(g_sig));
		return (1);
	}
	else if (fpid < 0)
		return (perror("error fork"), -1);
	g_sig = ft_get_exit_status(stat);
	if (piped)
		close((close(in[0]), in[1]));
	stat = ft_wait_for_child(fpid);
	if (g_sig != 0)
		return (g_sig);
	return (stat);
}

// g_sig = exbuilt(m, node -> expanded_args);

int	exeonecmd(t_minishell *m, t_node *node, bool piped)
{
	int	in[2];

	if (!piped)
		ft_isignals(m, 2);
	in[1] = dup((in[0] = dup(0), 1));
	if (ft_check_redirection(node) != 0)
		return (g_sig = 1, rstds(m, piped, in), 1);
	if (!node -> expanded_args)
	{
		g_sig = ft_check_redirection(node);
		return (rstds(m, piped, in), 0);
	}
	else if (ft_is_builtin((node -> expanded_args)[0]))
	{
		g_sig = ft_check_redirection(node);
		if (g_sig != ENO_SUCCESS)
			return (rstds(m, piped, in), ENO_GENERAL);
		g_sig = exbuilt(m, node -> expanded_args, node->args);
		return (rstds(m, piped, in), g_sig);
	}
	else
	{
		g_sig = ft_exec_child(m, node, in, piped);
		return (rstds(m, piped, in), g_sig);
	}
}
