/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:21:36 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/30 18:52:23 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "../minishell.h"

bool	ft_env_entry_exists(t_minishell *minishell, char *key);
char	*ft_get_envlst_val(t_minishell *minishell, char *key);
void	ft_update_envlst(t_minishell *minishell,
			char *key, char *value, bool create);
char	*ft_extract_key(t_minishell *minishell, char *str);
char	*ft_extract_value(char *str);
void	ft_init_envlst(t_minishell *minishell);
int		ft_cd(t_minishell *minishell, char **args);
int		ft_echo(char **args);
int		ft_env(t_minishell *minishell);
int		ft_pwd(void);
int		ft_export(t_minishell *minishell, char **argv);
int		ft_unset(t_minishell *minishell, char **args);
void	ft_exit(t_minishell *minishell, char **args, char *a);
int		ft_concatexport(char **eval, char *v);

#endif