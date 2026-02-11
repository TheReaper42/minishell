/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 09:56:03 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/28 22:39:02 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_get_next_token(t_minishell *minishell)
{
	minishell->curr_token = minishell->curr_token -> next;
}

bool	ft_is_tok_bin(t_minishell *minishell)
{
	t_token_type	type;

	if (!minishell->curr_token)
		return (false);
	type = minishell->curr_token->type;
	if (type == T_PIPE || type == T_AND || type == T_OR)
		return (true);
	return (false);
}

bool	ft_is_redir(t_token_type type)
{
	if (type == T_LESS || type == T_GREAT
		|| type == T_DLESS || type == T_DGREAT)
		return (true);
	return (false);
}

int	ft_prec(t_token_type type)
{
	if (type == T_OR || type == T_AND)
		return (0);
	return (1);
}

int	ft_curr_token_prec(t_minishell *minishell)
{
	return (ft_prec(minishell->curr_token->type));
}
