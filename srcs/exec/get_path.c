/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_path.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/02 11:16:07 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/01 19:47:04 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "exec.h"

static t_path	ft_get_env_path(char *path, char *cmd)
{
	size_t	i;
	t_err	err;
	char	*cmd_path;
	char	**split_path;

	split_path = ft_split(path, ':');
	i = 0;
	while (split_path[i])
	{
		cmd_path = ft_trash(ft_strjoin_with_f(
					ft_strdup(split_path[i]), ft_strdup(cmd), '/'), false);
		err = ft_check_exec(cmd_path, true, cmd);
		if (err.no == ENO_SUCCESS)
			return (ft_freetab(split_path),
				(t_path){(t_err){ENO_SUCCESS, 42, cmd_path}, cmd_path});
		i++;
	}
	if (err.no == ENO_CANT_EXEC && !ft_strncmp(cmd, "~", 2))
		return (ft_freetab(split_path), (t_path){(t_err){
			ENO_CANT_EXEC, ERRMSG_IS_DIRECTORY, cmd}, cmd_path});
	if (err.no == ENO_CANT_EXEC)
		return (ft_freetab(split_path), (t_path){(t_err){
			ENO_CANT_EXEC, ERRMSG_PERM_DENIED, cmd_path}, cmd_path});
	ft_freetab(split_path);
	return ((t_path){(t_err){ENO_NOT_FOUND, ERRMSG_CMD_NOT_FOUND, cmd}, NULL});
}

t_path	ft_get_path(t_minishell *minishell, char *cmd)
{
	char	*value;

	if (*cmd == '\0')
		return ((t_path){
			(t_err){ENO_NOT_FOUND, ERRMSG_CMD_NOT_FOUND, cmd}, NULL});
	if (ft_strnstr(cmd, "/", ft_strlen(cmd)))
		return ((t_path){ft_check_exec(cmd, false, cmd), cmd});
	value = ft_get_envlst_val(minishell, "PATH");
	if (value)
		return (ft_get_env_path(value, cmd));
	return ((t_path){(t_err){ENO_NOT_FOUND, ERRMSG_NO_SUCH_FILE, cmd}, NULL});
}
