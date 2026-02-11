/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:34:02 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/02 11:41:27 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H

# include "../minishell.h"

int		ft_err_msg(t_err err);
int		exbuilt(t_minishell *minishell, char **args, char *a);
bool	ft_is_builtin(char *arg);
int		ft_out(t_io_node *io_list, int *status);
int		ft_in(t_io_node *io_list, int *status);
int		ft_append(t_io_node *io_list, int *status);
int		exeonecmd(t_minishell *minishell, t_node *node, bool piped);
void	*ft_trash(void *ptr, bool clean);
bool	ft_is_delimiter(char *delimiter, char *str);
int		ft_get_exit_status(int status);
int		exenode(t_minishell *minishell, t_node *tree, bool piped);
t_err	ft_check_exec(char *file, bool c, char *cmd);
t_err	ft_check_read(char *file);
t_err	ft_check_write(char *file);
t_path	ft_get_path(t_minishell *minishell, char *cmd);
void	ft_init_tree(t_minishell *minishell, t_node *node);

#endif