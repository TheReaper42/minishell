/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_helpers.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 10:37:32 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/30 18:34:29 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

bool	ft_get_io_list(t_minishell *minishell, t_io_node **io_list)
{
	t_token_type		redir_type;
	t_io_node			*tmp_io_node;

	if (minishell->parse_err.type)
		return (false);
	while (minishell->curr_token && ft_is_redir(minishell->curr_token->type))
	{
		redir_type = minishell->curr_token->type;
		ft_get_next_token(minishell);
		if (!minishell->curr_token)
			return (ft_set_parse_err(minishell, E_SYNTAX), false);
		if (minishell->curr_token->type != T_IDENTIFIER)
			return (ft_set_parse_err(minishell, E_SYNTAX), false);
		tmp_io_node = ft_new_io_node(redir_type, minishell->curr_token->value);
		if (!tmp_io_node)
			return (ft_set_parse_err(minishell, E_MEM), false);
		ft_append_io_node(io_list, tmp_io_node);
		ft_get_next_token(minishell);
	}
	return (true);
}

bool	ft_join_args(t_minishell *minishell, char **args)
{
	char	*to_free;

	if (minishell->parse_err.type)
		return (false);
	if (!*args)
		*args = ft_strdup("");
	if (!*args)
		return (false);
	while (minishell->curr_token
		&& minishell->curr_token -> type == T_IDENTIFIER)
	{
		to_free = *args;
		*args = ft_strjoin_with(*args, minishell->curr_token -> value, ' ');
		if (!*args)
			return (free(to_free), false);
		free(to_free);
		ft_get_next_token(minishell);
	}
	return (true);
}

t_node	*ft_get_simple_cmd(t_minishell *minishell)
{
	t_node	*node;

	if (minishell->parse_err.type)
		return (NULL);
	node = ft_new_node(N_CMD);
	if (!node)
		return (ft_set_parse_err(minishell, E_MEM), NULL);
	while (minishell->curr_token
		&& (minishell->curr_token->type == T_IDENTIFIER
			|| ft_is_redir(minishell->curr_token->type)))
	{
		if (minishell->curr_token->type == T_IDENTIFIER)
		{
			if (!ft_join_args(minishell, &(node -> args)))
				return (ft_clear_cmd_node(node),
					ft_set_parse_err(minishell, E_MEM), NULL);
		}
		else if (ft_is_redir(minishell->curr_token->type))
		{
			if (!ft_get_io_list(minishell, &(node->io_list)))
				return (ft_clear_io_list(&(node->io_list)),
					free(node->args), free(node), NULL);
		}
	}
	return (node);
}
