/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:23:05 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/22 17:17:43 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "../minishell.h"

int		ft_appseparator(t_token_type type, char **line_ptr,
			t_token **token_list);
int		ft_appid(t_minishell *minishell,
			char **line_ptr, t_token **token_list);
t_token	*ft_token_handler(t_minishell *minishell, char *line, int e);
t_token	*ft_new_token(char *value, t_token_type type);
void	ft_token_list_add_back(t_token **lst, t_token *new_token);
void	ft_clear_token_list(t_token **lst);
int		ft_isquote(char c);
int		ft_issep(char *s);
void	ft_skipspaces(char **line);
bool	ft_skipquotes(char *line, size_t *i);
void	ft_prtquote_err(t_minishell *minishell, char c);
t_token	*lexing(t_minishell *minishell);

#endif