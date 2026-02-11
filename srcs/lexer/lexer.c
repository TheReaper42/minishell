/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 12:31:39 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/27 20:47:22 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

t_token	*lexing(t_minishell *minishell)
{
	char	*line;
	t_token	*token_list;

	if (!minishell->line)
		(ft_putstr_fd("exit\n", 1), exit(g_sig));
	if (minishell->line[0])
		add_history(minishell->line);
	line = minishell->line;
	token_list = ft_token_handler(minishell, line, 0);
	free(line);
	minishell->line = NULL;
	if (minishell->line)
		free(minishell->line);
	return (token_list);
}
