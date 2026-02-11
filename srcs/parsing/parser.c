/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/29 09:51:08 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:51:30 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parsing.h"

t_node	*ft_term(t_minishell *minishell)
{
	t_node	*node;

	if (minishell->parse_err.type)
		return (NULL);
	if (ft_is_tok_bin(minishell)
		|| minishell->curr_token->type == T_C_PARENT)
		return (ft_set_parse_err(minishell, E_SYNTAX), NULL);
	else if (minishell->curr_token->type == T_O_PARENT)
	{
		ft_get_next_token(minishell);
		node = ft_expression(minishell, 0, NULL, NULL);
		if (!node)
			return (ft_set_parse_err(minishell, E_MEM), NULL);
		if (!minishell->curr_token
			|| minishell->curr_token->type != T_C_PARENT)
			return (ft_set_parse_err(minishell, E_SYNTAX), node);
		ft_get_next_token(minishell);
		return (node);
	}
	else
		return (ft_get_simple_cmd(minishell));
}

t_node	*ft_expression(t_minishell *minishell, int min_prec,
	t_node *left, t_node *right)
{
	int				n_prec;
	t_token_type	op;

	if (minishell->parse_err.type || !minishell->curr_token)
		return (NULL);
	left = ft_term(minishell);
	if (!left)
		return (NULL);
	while (ft_is_tok_bin(minishell)
		&& ft_curr_token_prec(minishell) >= min_prec)
	{
		op = minishell->curr_token->type;
		ft_get_next_token(minishell);
		if (!minishell->curr_token)
			return (ft_set_parse_err(minishell, E_SYNTAX), left);
		n_prec = ft_prec(op) + 1;
		right = ft_expression(minishell, n_prec, NULL, NULL);
		if (!right)
			return (left);
		left = ft_combine(minishell, op, left, right);
		if (!left)
			return (ft_clear_ast(minishell, &left),
				ft_clear_ast(minishell, &right), NULL);
	}
	return (left);
}

t_node	*ft_combine(t_minishell *minishell,
	t_token_type op, t_node *left, t_node *right)
{
	t_node	*node;

	if (minishell->parse_err.type)
		return (NULL);
	node = ft_new_node(ft_get_node_type(op));
	if (!node)
		return (ft_set_parse_err(minishell, E_MEM), NULL);
	node -> left = left;
	node -> right = right;
	return (node);
}

int	ft_parse(t_minishell *minishell)
{
	t_node	*ast;

	if (minishell->tokens != NULL)
		minishell->curr_token = minishell->tokens;
	ast = ft_expression(minishell, 0, NULL, NULL);
	if (minishell->curr_token)
	{
		minishell->ast = ast;
		return (ft_set_parse_err(minishell, E_SYNTAX), 1);
	}
	minishell->ast = ast;
	return (0);
}
