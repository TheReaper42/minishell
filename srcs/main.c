/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmagnero <pmagnero@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/03/28 11:01:39 by dzolotuk          #+#    #+#             */
/*   Updated: 2024/05/02 11:42:29 by pmagnero         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_sig;

	// minishell->stdin = dup(STDIN_FILENO);
	// minishell->stdout = dup(STDOUT_FILENO);
	// if (!isatty(STDIN_FILENO))
	// 	exit((write(2, "Really ?!\n", 10), 1));
	// ft_putstr_fd(WELCOME, 1);
static void	init(t_minishell *minishell, char **env, int argc, char **argv)
{
	if (!isatty(STDIN_FILENO))
		exit((write(2, "Really ?!\n", 10), 1));
	ft_putstr_fd(WELCOME, 1);
	*minishell = (t_minishell){0};
	minishell->prompt = (char *)malloc(sizeof(char ) * (200));
	if (!minishell->prompt)
		return ;
	ft_bzero(minishell->prompt, 200);
	minishell->line = NULL;
	minishell->environ = env;
	ft_init_envlst(minishell);
	tcgetattr(STDIN_FILENO, &minishell->oterm);
	minishell->c = (argc == 3 && !ft_strcmp("-c", argv[1]));
}

static void	process(t_minishell *minishell)
{
	ft_init_tree(minishell, minishell->ast);
	g_sig = exenode(minishell, minishell->ast, false);
	ft_clear_ast(minishell, &minishell->ast);
}

static void	get_pwd(t_minishell *mini, char *fpwd, int i, int j)
{
	char	**p;
	char	t[100];
	int		len;

	len = -1;
	ft_bzero(t, 100);
	ft_strlcat(mini->prompt, " ", 200);
	ft_strlcat(mini->prompt, "/", 200);
	p = ft_split(fpwd, '/');
	while (p[++len])
		;
	while (p[++i])
	{
		if (i < len - 1)
		{
			t[++j] = p[i][0];
			t[++j] = '/';
		}
	}
	ft_strlcat(mini->prompt, t, 200);
	if (i > 0)
		ft_strlcat(mini->prompt, p[i - 1], 200);
	ft_freetab(p);
}

static void	update_name(t_minishell *mini, char **env, char *pwd, int i)
{
	bool	a;

	a = true;
	while (env[++i])
	{
		if (!ft_strncmp(env[i], "USER=", 5) && ft_strlen(env[i]) <= 40)
		{
			a = false;
			ft_strlcat(mini->prompt, env[i] + 5, 200);
			break ;
		}
	}
	if (a == true)
		ft_strlcat(mini->prompt, "KEK", 200);
	pwd = getcwd(pwd, 0);
	if (!pwd)
		return ;
	get_pwd(mini, pwd, -1, -1);
	ft_strlcat(mini->prompt, " > ", 200);
	free(pwd);
	mini->line = readline(mini->prompt);
	ft_bzero(mini->prompt, 200);
}

// c = (argc == 3 && !ft_strcmp("-c", argv[1]));

int	main(int argc, char **argv, char **env)
{
	t_minishell	m;

	init(((void)argc, &m), env, argc, argv);
	while (1)
	{
		if (m.c)
			m.line = ft_strdup(argv[2]);
		else
			update_name((ft_isignals(&m, 1), &m), env, NULL, -1);
		m.tokens = lexing(&m);
		if (!m.tokens)
			continue ;
		ft_parse(&m);
		if (m.parse_err.type)
		{
			ft_handle_parse_err(&m);
			continue ;
		}
		process(&m);
		if (m.c)
			break ;
		ft_clear_ast(&m, (&m.ast));
	}
	return (ft_trash(NULL, 0), ft_clean(&m), tcsetattr(0, 0, &m.oterm), g_sig);
}
