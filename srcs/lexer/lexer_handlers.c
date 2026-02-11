/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_handlers.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 12:33:31 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/27 20:47:22 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "lexer.h"

int	ft_handle_separator(char **line_ptr, t_token **token_list)
{
	if (!ft_strncmp(*line_ptr, "<<", 2))
		return (ft_appseparator(T_DLESS, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, ">>", 2))
		return (ft_appseparator(T_DGREAT, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, "<", 1))
		return (ft_appseparator(T_LESS, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, ">", 1))
		return (ft_appseparator(T_GREAT, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, "(", 1))
		return (ft_appseparator(T_O_PARENT, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, ")", 1))
		return (ft_appseparator(T_C_PARENT, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, "&&", 2))
		return (ft_appseparator(T_AND, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, "||", 2))
		return (ft_appseparator(T_OR, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, "&", 1))
		return (ft_appseparator(T_AMP, line_ptr, token_list) && 1);
	else if (!ft_strncmp(*line_ptr, ";", 1))
		return (ft_appseparator(T_SEM_COL, line_ptr, token_list) && 1);
	else
		return (ft_appseparator(T_PIPE, line_ptr, token_list) && 1);
}

t_token	*ft_token_handler(t_minishell *minishell, char *line, int e)
{
	t_token	*token_list;

	token_list = NULL;
	if (!ft_strncmp(line, ".", 2))
	{
		ft_putstr_fd("bash: .: filename argument required\n",
			(g_sig = 2, e = 1, 2));
		ft_putstr_fd(".: usage: . filename [arguments]\n", 2);
	}
	while (*line)
	{
		if (e)
			return (ft_clear_token_list(&token_list), NULL);
		if (ft_isspace(*line))
			ft_skipspaces(&line);
		else if (!ft_strncmp(line, "<", 1) || !ft_strncmp(line, ">", 1)
			|| !ft_strncmp(line, "|", 1) || !ft_strncmp(line, "&&", 2)
			|| !ft_strncmp(line, "(", 1) || !ft_strncmp(line, ")", 1)
			|| !ft_strncmp(line, "&", 1) || !ft_strncmp(line, "||", 1)
			|| !ft_strncmp(line, ";", 1))
			e = (!ft_handle_separator(&line, &token_list) && 1);
		else
			e = (!ft_appid(minishell, &line, &token_list) && 1);
	}
	return (token_list);
}
