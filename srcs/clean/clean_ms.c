/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_ms.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 13:42:07 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:47:34 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	ft_clear_envlst(t_minishell *minishell)
{
	t_env	*envlst;
	t_env	*envlst_tofree;

	envlst = minishell->envlst;
	while (envlst)
	{
		envlst_tofree = envlst;
		envlst = envlst->next;
		free(envlst_tofree);
	}
	minishell->envlst = NULL;
}

	// if (close(minishell->stdin) < 0 || close(minishell->stdout) < 0)
	// 	return ;
void	ft_clean(t_minishell *minishell)
{
	if (!minishell->c)
		ft_trash(NULL, true);
	ft_clear_ast(minishell, &minishell->ast);
	ft_clear_envlst(minishell);
	rl_clear_history();
	if (minishell->prompt)
		free(minishell->prompt);
}
