/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:25:51 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:51:40 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H

# include "../minishell.h"
# include "../exec/exec.h"

void		ft_freetab(char **tofree);
void		ft_clear_cmd_node(t_node *node);
void		ft_clear_ast(t_minishell *minishell, t_node **ast);
void		ft_set_parse_err(t_minishell *minishell, t_parse_err_type type);
void		ft_handle_parse_err(t_minishell *minishell);
t_node		*ft_get_simple_cmd(t_minishell *minishell);
t_node_type	ft_get_node_type(t_token_type type);
t_node		*ft_new_node(t_node_type type);
t_io_node	*ft_new_io_node(t_token_type type, char *value);
void		ft_append_io_node(t_io_node **lst, t_io_node *new);
void		ft_get_next_token(t_minishell *minishell);
bool		ft_is_tok_bin(t_minishell *minishell);
bool		ft_is_redir(t_token_type type);
int			ft_prec(t_token_type type);
int			ft_curr_token_prec(t_minishell *minishell);
t_node		*ft_expression(t_minishell *minishell,
				int min_prec, t_node *left, t_node *right);
t_node		*ft_combine(t_minishell *minishell,
				t_token_type op, t_node *left, t_node *right);
int			ft_parse(t_minishell *minishell);
void		ft_clear_io_list(t_io_node **lst);

#endif