/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dzolotuk <dzolotuk@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 11:09:43 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/16 14:45:41 by dzolotuk         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

static bool	ft_isnumber(char *s)
{
	int	i;

	i = 0;
	if (*s == '-')
		i++;
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (false);
		i++;
	}
	return (true);
}

static void	ft_skipspaces_and_get_sign(char *s, int *i, int *sign)
{
	while (s[*i] && s[*i] == ' ')
		(*i)++;
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
			*sign *= -1;
		(*i)++;
	}
}

// ft_clean(minishell),
// ft_clean(minishell),

static int	ft_exittoi(t_minishell *minishell, char *s)
{
	int					i;
	int					sign;
	int					ecode;
	unsigned long long	result;

	i = 0;
	sign = 1;
	(void)minishell;
	ft_skipspaces_and_get_sign(s, &i, &sign);
	if (!ft_isnumber(s + i))
	{
		ecode = ft_err_msg((t_err){ENOENT, ERRMSG_NUMERIC_REQUI, s});
		(exit(ecode));
	}
	result = 0;
	while (s[i])
	{
		result = (result * 10) + (s[i] - '0');
		if (result > LONG_MAX)
			(exit(ft_err_msg((t_err){ENOENT, ERRMSG_NUMERIC_REQUI, s})));
		i++;
	}
	return ((result * sign) % 256);
}

void	ft_exit(t_minishell *minishell, char **args, char *a)
{
	int	ecode;
	int	i;
	int	len;

	ecode = g_sig;
	if (args[1])
	{
		if (args[2] && ft_isnumber(args[1]))
			exit(ft_err_msg(
					(t_err){ENO_GENERAL, ERRMSG_TOO_MANY_ARGS, NULL}));
		else
			ecode = ft_exittoi(minishell, args[1]);
	}
	i = -1;
	len = ft_strlen(a);
	while (a[++i])
	{
		if (i < len - 1 && a[i] == '\"' && a[i + 1] == '\"')
		{
			exit(ft_err_msg(
					(t_err){ENOENT, ERRMSG_NUMERIC_REQUI, NULL}));
			break ;
		}
	}
	(ft_putstr_fd("exit\n", 1), exit(ecode));
}
// , ft_clean(minishell)