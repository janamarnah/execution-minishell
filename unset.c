#include "builtins.h"

static void	unset_error(const char *arg, int fd);
	//convert to (char *) when its given to [ft_putstr_fd]
	//same as export
static void	freenode(t_env *node)
{
	if (!node)
		return ;
	free(node->key);
	free(node->value);
	free(node);
}

static void	removekey(t_env **env, const char *key)
{
	t_env	*tmp;
	t_env	*prev;

	if (!env || !*env || !key)
		return ;
	tmp = *env;
	prev = NULL;
	while (tmp)
	{
		if (tmp->key && ft_strcmp(tmp->key, key) == 0)
		{
			if (prev)
				prev->next = tmp->next;
			else
				(*env)->next = tmp->next;
			freenode(tmp);
			return ;
		}
		prev = tmp;
		tmp = tmp->next;
	}
}

int	builtinunset(char **args, t_env **env, int fd)
{
	int	i;
	int	status;

	if (!env || !args)
		return (1);
	i = 0;
	while (args[i])
	{
		if (!valid_identifier(args[i]))
		{
			unset_error(args[i], fd);
			status = 1;
		}
		else
			removekey(env, args[i]);
		i++;
	}
	return (status);
}
