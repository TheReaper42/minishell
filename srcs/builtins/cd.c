/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/18 10:25:28 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:35:54 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "builtins.h"

static int	ft_change_pwd(t_minishell *minishell)
{
	char	*cwd;

	cwd = getcwd(NULL, 0);
	if (!cwd)
		return (1);
	return (ft_update_envlst(minishell, "PWD", cwd, false), free(cwd), 0);
}

static int	ft_cd_home(t_minishell *minishell)
{
	char		*home;

	ft_update_envlst(minishell, "OLDPWD",
		ft_get_envlst_val(minishell, "PWD"), true);
	home = ft_get_envlst_val(minishell, "HOME");
	if (!home)
		return (ft_putstr_fd ("minishell: cd: HOME not set\n", 2), 1);
	if (chdir(home) == ENO_SUCCESS)
		return (ft_update_envlst(minishell, "PWD", home, false), 0);
	return (1);
}

static int	ft_cd_path(t_minishell *minishell)
{
	char		*path;

	path = ft_get_envlst_val(minishell, "OLDPWD");
	if (!path)
		return (ft_putstr_fd ("minishell: cd: OLDPWD not set\n", 2), 1);
	ft_update_envlst(minishell, "OLDPWD",
		ft_get_envlst_val(minishell, "PWD"), true);
	if (chdir(path) == ENO_SUCCESS)
		return (ft_update_envlst(minishell, "PWD", path, false), 0);
	return (1);
}

static int	ft_cd_err_msg(char *err_msg)
{
	ft_putstr_fd("minishell: cd: `", 2);
	ft_putstr_fd(err_msg, 2);
	ft_putstr_fd("': No such file or directory\n", 2);
	return (1);
}

int	ft_cd(t_minishell *minishell, char **args)
{
	int	i;

	i = -1;
	while (args[++i])
		;
	if (i > 2)
		return (ft_putstr_fd("minishell: cd: too many arguments\n", 2), 1);
	if (!args[1] || args[1][0] == '~')
		return (ft_cd_home(minishell));
	if (args[1][0] == '-')
		return (ft_cd_path(minishell));
	if (chdir(args[1]) != ENO_SUCCESS)
		return (ft_cd_err_msg(args[1]));
	ft_update_envlst(minishell, "OLDPWD",
		ft_get_envlst_val(minishell, "PWD"), true);
	return (ft_change_pwd(minishell));
}
