#include "builtins.h"

t_env	*findenv(t_env *env, const char	*key)
{
	while (env)
	{
		if (env->key && env && ft_strcmp(key, env->key) == 0)
			return (env);
		env = env->next;
	}
	return (NULL);
}
t_env *newenv(const char *key, const char *value)
{
	t_env	*node;

	node = (t_env *)malloc(sizeof(t_env));
	if (!node)
		return (NULL);
	node->key = ft_strdup(key);
	if (!node->key)
	{
		free(node);
		return (NULL);
	}
	if (value)
	{
		node->value = ft_strdup(value);
		if (!node->value)
		{
			free(node->key);
			free(node);
			return (NULL);
		}
	}
	else
		node->value = NULL;
	node->next = NULL;
	return (node);
}
void addnode(t_env **env, t_env *node)
{
	t_env	*tmp;

	if (!env || !node)
		return ;
	if (!*env)
	{
		*env = node;
		return ;
	}
	tmp = (*env);
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = node;
}

static int	updateenv(t_env **env, const char *key, const char *value)
{
	t_env	*node;
	char	*updatedvalue;

	if (!env || !key || key[0] == '\0')
		return (1);
	node = findenv(*env,key);
	if (node)
	{
		updatedvalue = NULL;
		if (value)
		{
			updatedvalue = ft_strdup(value);
			if (!updatedvalue)
				return (1);
		}
		free(node->value);
		node->value = updatedvalue;
		return (0);
	}
	node = newenv(key, value);
	if (!node)
		return (1);
	addnode(env, node);
	return (0);
}

int		builtincd(char **args, t_env **env, int fd)
{
	char	*oldpwd;
	char	*path;
	char	*currentpwd;

	path = args[1];
	if (!getcwd(oldpwd, MAXPATH))
	{
		errormsg("cd", " No such file or directory", fd);
		return (1);
	}
	if (chdir(path) == -1)
	{
		errormsg("cd", " No such file or directory", fd);
		return (1);
	}
	if (!getcwd(currentpwd, MAXPATH))
	{
		errormsg("cd", " No such file or directory", fd);
		return (1);
	}
	if (updateenv(env, "OLDPWD", oldpwd))
		return (1);
	if (updateenv(env, "PWD", currentpwd))
		return (1);
}
