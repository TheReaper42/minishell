/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expander.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 11:43:03 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/28 22:37:37 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANDER_H
# define EXPANDER_H

# include "../minishell.h"

bool	ft_match_star(char *pattern, char *str);
char	*ft_clean_empty_strs(char *str);
bool	ft_is_valid_var_char(char c);
char	*ft_handle_normal_str(char *str, size_t *i);
char	*ft_handle_squotes(char *str, size_t *i);
char	*ft_handle_dquotes(t_minishell *minishell, char *str, size_t *i);
char	**ft_expand(t_minishell *minishell, char *str);
char	**ft_expander_split(const char *s);
char	**ft_join_str_arrs(char ***str_arrs);
char	*ft_handle_dollar(t_minishell *minishell, char *str, size_t *i);
bool	ft_contains_asterisk(char *str);
size_t	ft_str_arr_len(char **str_arr);
size_t	ft_match_count(char *pattern);
void	ft_free_char3(char ***tofree);
char	**ft_globber(char **expanded);
void	ft_heredoc_expander(t_minishell *minishell, char *str, int fd);
char	*ft_strip_quotes(char *str);

#endif