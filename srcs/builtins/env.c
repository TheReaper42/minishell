/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:21:09 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:47:04 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

char	*ft_extract_key(t_minishell *minishell, char *str)
{
	size_t	i;
	char	*res;

	i = 0;
	while (str[i])
	{
		if (str[i] == '+')
			minishell->exportp = 1;
		if (str[i] == '=' || str[i] == '+')
			return (ft_trash(ft_substr(str, 0, i), false));
		i++;
	}
	res = ft_strdup(str);
	ft_trash(res, false);
	return (res);
}

char	*ft_extract_value(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '+')
			i++;
		if (str[i] == '=')
		{
			i++;
			return (ft_trash(
					ft_substr(str, i, ft_strlen(str) - 1), false));
		}
		i++;
	}
	return (NULL);
}

void	ft_init_envlst(t_minishell *minishell)
{
	int		i;
	char	**environ;
	char	*key;
	char	*value;

	environ = minishell->environ;
	if (!environ)
		return ;
	i = 0;
	while (environ[i])
	{
		key = ft_extract_key(minishell, environ[i]);
		value = ft_extract_value(environ[i]);
		ft_update_envlst(minishell, key, value, true);
		i++;
	}
}

int	ft_concatexport(char **eval, char *v)
{
	char	*t;

	t = malloc(ft_strlen(*eval) + ft_strlen(v) + 1);
	if (!t)
		return (0);
	ft_bzero(t, ft_strlen(*eval) + ft_strlen(v) + 1);
	ft_strlcat(t, *eval, ft_strlen(*eval) + ft_strlen(v) + 1);
	ft_strlcat(t, v, ft_strlen(*eval) + ft_strlen(v) + 1);
	free((*eval = ft_trash(ft_strdup(t), false), t));
	return (1);
}

int	ft_env(t_minishell *minishell)
{
	t_env	*list;

	list = minishell->envlst;
	while (list)
	{
		if (list->value != NULL)
			printf("%s=%s\n", list->key, list->value);
		list = list->next;
	}
	return (ENO_SUCCESS);
}
