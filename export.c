#include "builtins.h"
//[fineenv] [newenv] [addnode] from cd

static void	export_error(const char *arg, int fd);
	//convert to (char *) when its given to [ft_putstr_fd]

static int	setenv(t_env **env, const char *key, const char *value, int valueprovided)
{
	t_env	*found;
	t_env	*node;

	if (!env || !key)
		return (1);
	found = findenv(*env, key);
	if (found)
	{
		if (valueprovided)
		{
			free(found->value);
			if (value)
				found->value = ft_strdup(value);
			else
				found->value = ft_strdup("");
			if(!found->value)
				return (1);
		}
		return (0);
	}
	if (!valueprovided)
		node = newenv(key, NULL);
	else
	{
		if (value)
			node = newenv(key, value);
		else
			node = newenv(key, "");
	}
	if (!node)
		return (1);
	addnode(env, node);
	return (0);
}
//sorting env needs:1. count how many lines we have 2.swap func 
//3.going through each line and see if the current key > next key : swap

static int	countlines(t_env *env)
{
	int	counter;

	counter = 0;
	while(env)
	{
		counter++;
		env = env->next;
	}
	return (counter);
}

static void	swapkeys(t_env **key1, t_env **key2)
{
	t_env	*tmp;

	tmp = *key1;
	*key1 = *key2;
	*key2 = tmp;
}
static void	sortenv(t_env **env, int counter)
{
	int	i;
	int	j;

	i = 0;
	while(i < counter - 1)
	{
		j = 0;
		while(j < counter - 1 - i)
		{
			if(ft_strcmp(env[j]->key, env[j + 1]->key) > 0)
				swapkeys(env[j], env[j+1]);
			j++;
		}
		i++;
	}
}
static void	printandescape(const char *str, int fd)
{
	int	i;

	i = 0;
	while(str && str[i])
	{
		if (str[i] == '"' || str[i] == '\\')
			ft_putstr_fd("\\", fd);
		ft_putchar_fd(str[i], fd);
		i++;
	}
}
static t_env	**copyenv(t_env *env)
{
	int		counter;
	int		i;
	t_env	**str;

	i = 0;
	counter = countlines(env);
	str = (t_env **)malloc(sizeof(t_env *) * counter);
	if (!str)
		return (NULL);
	while (env)
	{
		str[i++] = env;
		env = env->next;
	}
	sortenv(str,counter);
	return (str);
}
static int	printenv(t_env *env, int fd)
{
	int		i;
	int		counter;
	t_env	**str;

	counter = countlines(env);
	i = 0;
	str = copyenv(env);
	if (!str)
		return (1);
	while (i < counter)
	{
		ft_putstr_fd("declare -x ", fd);
		ft_putstr_fd(str[i]->key, fd);
		if (str[i]->value)
		{
			ft_putstr_fd("=\"", fd);
			printandescape(str[i]->value, fd);
			ft_putstr_fd("\"", fd);
		}
		ft_putstr_fd("\n", 1);
		i++;
	}
	free(str);
	return (0);
}
static int	parsearg(const char *arg, char **key, char **value, int flag)
{
	char	*findeq;
	size_t	keylength;

	*key = NULL;
	*value = NULL;
	flag = 0;
	findeq = ft_strchr(arg, '=');
	if (!findeq)
	{
		*key = ft_strdup(arg);
		if (!*key)
			return (1);
		flag = 0;
		return (0);
	}
	keylength = (size_t)(findeq - arg);
	*key = ft_substr(arg, 0, keylength);
	if (!*key)
		return (1);
	*value = ft_strdup(findeq + 1);
	if (!*value)
	{
		free(*key);
		*key = NULL;
		return (1);
	}
	flag = 1;
	return (0);
}

int	builtinexport(char **args, t_env **env, int fd)
{
	int		status;
	int		i;
	int		valueprovided;
	char	*key;
	char	*value;


	if (!env || !args)
		return (1);
	if (!args[1])
		return (printenv(*env, fd));
	status = 0;
	i = 1;
	while (args[i])
	{
		if (!valid_identifier(args[i]))
		{
			export_error(args[i], fd);
			status = 1;
		}
		else
		{
			if ((parsearg(args[i], &key, &value, &valueprovided)) != 0)
				return (1);
			if ((setenv(env, key, value, valueprovided))!= 0)
			{
				free(key);
				free(value);
				return (1);
			}
			free(key);
			free(value);
		}
		i++;
	}
	return (status);
}
