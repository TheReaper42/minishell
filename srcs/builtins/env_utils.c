/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:42:38 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:47:04 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

bool	ft_env_entry_exists(t_minishell *minishell, char *key)
{
	t_env	*envlst;

	envlst = minishell->envlst;
	while (envlst)
	{
		if (!ft_strcmp(key, envlst->key))
			return (true);
		envlst = envlst->next;
	}
	return (false);
}

static t_env	*ft_envlst_new(char *key, char *value)
{
	t_env	*new;

	new = (t_env *)ft_calloc(1, sizeof(t_env));
	if (!new)
		return (NULL);
	new->key = ft_trash(ft_strdup(key), false);
	if (value)
		new->value = ft_trash(ft_strdup(value), false);
	new->next = NULL;
	return (new);
}

char	*ft_get_envlst_val(t_minishell *minishell, char *key)
{
	t_env	*envlst;

	envlst = minishell->envlst;
	while (envlst)
	{
		if (!ft_strcmp(key, envlst->key))
			return (envlst->value);
		envlst = envlst->next;
	}
	return (NULL);
}

static void	ft_envlst_back(t_minishell *minishell, t_env *new)
{
	t_env	*curr;

	if (!minishell->envlst)
	{
		minishell->envlst = new;
		return ;
	}
	curr = minishell->envlst;
	while (curr && curr->next)
		curr = curr->next;
	curr->next = new;
}

void	ft_update_envlst(t_minishell *minishell,
	char *key, char *v, bool create)
{
	t_env	*e;

	e = minishell->envlst;
	while (e)
	{
		if (!ft_strcmp(key, e->key))
		{
			if (v && !minishell->exportp)
				e->value = ft_trash(ft_strdup(v), false);
			else if (v && minishell->exportp)
			{
				if (!ft_concatexport(&e->value, v))
					return ;
			}
			return ;
		}
		e = e->next;
	}
	if (create)
		ft_envlst_back(minishell, ft_envlst_new(key, v));
}
