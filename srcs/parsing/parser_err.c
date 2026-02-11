/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_err.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 09:58:18 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:48:36 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

void	ft_set_parse_err(t_minishell *minishell, t_parse_err_type type)
{
	minishell->parse_err.type = type;
}

void	ft_handle_parse_err(t_minishell *minishell)
{
	t_parse_err_type	type;
	t_token_type		token_type;
	char				**types;

	types = (char *[]){"T_IDENTIFIER",
		"<", ">", "<<", ">>", "|", "(", ")", "&&", "||", "&", ";", "newline"};
	type = minishell->parse_err.type;
	(void)token_type;
	(void)types;
	if (type)
	{
		if (type == E_SYNTAX)
		{
			if (!minishell->curr_token)
				token_type = T_NL;
			else
				token_type = minishell->curr_token->type;
			ft_putstr_fd("minishell: syntax error near unexpected token `", 2);
			ft_putstr_fd(types[token_type], 2);
			ft_putstr_fd("'\n", 2);
			g_sig = 2;
		}
		ft_clear_ast(minishell, &minishell->ast);
		ft_bzero(&minishell->parse_err, sizeof(t_parse_err));
	}
}
