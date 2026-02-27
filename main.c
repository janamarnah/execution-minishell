#include "builtins.h"

static t_env	*init_env(char **envp)
{
    t_env	*head;
    t_env	*node;
    char	*eq;
    int		i;

	i = 0;
	head = NULL;

    if (!envp)
        return (NULL);
    while (envp[i])
    {
        eq = ft_strchr(envp[i], '=');
        if (!eq)
        {
            i++;
            continue;
        }
        node = malloc(sizeof(t_env));
        if (!node)
            return (NULL);

        node->key = ft_substr(envp[i], 0, eq - envp[i]);
        node->value = ft_strdup(eq + 1);
        node->next = head;
        head = node;
        i++;
    }
    return (head);
}

static void	free_env(t_env *env)
{
    t_env	*tmp;
    while (env)
    {
        tmp = env->next;
        free(env->key);
        free(env->value);
        free(env);
        env = tmp;
    }
}

int	main(int argc, char **argv, char **envp)
{
	t_shell		shellstate;
	t_command	*cmd;
	char		*line;
	t_token		*tokens;
    t_pipeline 	*pl;

	(void)argc;
	(void)argv;

	shellstate.exitstatus = 0;
	shellstate.env = init_env(envp);
	installsig();
	while (1)
	{
		line = readline("minishell$ ");
		if (!line)
			break ;
		if (g_lastsig == SIGINT)
		{
			shellstate.exitstatus = 130;
			g_lastsig = 0;
			free(line);
			continue ;
		}
		if (*line == '\0')
		{
			free(line);
			continue;
		}
		add_history(line);
		tokens = lex_line(line);
		if (tokens)
		{
			pl = parse_pipeline(tokens);
			free_tokens(tokens);
			if (pl)
			{
				dispatcherexecute(&shellstate, pl);
				free_pipeline(pl);
			}
		}
		free(line);
	}
	free_env(shellstate.env);
	return (shellstate.exitstatus);
}
