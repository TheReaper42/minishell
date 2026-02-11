/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 10:41:59 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/04/30 20:01:45 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

static int	ft_export_err_msg(char *identifier)
{
	ft_putstr_fd("minishell: export: `", 2);
	ft_putstr_fd(identifier, 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
	return (1);
}

static void	ft_export_list(t_minishell *minishell)
{
	t_env	*list;
	size_t	i;

	list = minishell->envlst;
	while (list)
	{
		if (list->value != NULL && (ft_strcmp(list->key, "_") != 0))
		{
			printf("declare -x %s=\"", list->key);
			i = 0;
			while ((list->value)[i])
			{
				if ((list->value)[i] == '$' || (list->value)[i] == '"')
					printf("\\%c", (list->value)[i++]);
				else
					printf("%c", (list->value)[i++]);
			}
			printf("\"\n");
		}
		else if (list->value == NULL && (ft_strcmp(list->key, "_") != 0))
			printf("declare -x %s\n", list->key);
		list = list->next;
	}
}

static int	ft_check_key(char *str)
{
	int	i;

	i = 1;
	if (!ft_isalpha(*str) && *str != '_')
		return (0);
	while (str[i] && str[i] != '=' && str[i] != '+')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

int	ft_export(t_minishell *minishell, char **argv)
{
	int		i;
	int		ecode;
	char	*key;

	ecode = 0;
	i = 0;
	key = NULL;
	if (!argv[1])
		return (ft_export_list(minishell), 0);
	while (argv[++i])
	{
		if (ft_check_key(argv[i]) == 0)
			ecode = ft_export_err_msg(argv[i]);
		else
		{
			key = ft_extract_key(minishell, argv[i]);
			if (ft_env_entry_exists(minishell, key))
				ft_update_envlst(minishell, key, ft_extract_value(argv[i]), 0);
			else
				ft_update_envlst(minishell, key, ft_extract_value(argv[i]), 1);
		}
	}
	if (key)
		free(key);
	return (minishell->exportp = 0, ecode);
}
