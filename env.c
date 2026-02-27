#include "builtins.h"

int	builtinenv(char **argv, t_env *env, int fd)
{
	if (argv[1])
	{
		errormsg("env", "too many arguments", fd);
		return (1);
	}
	while(env)
	{
		if(env->value)
		{
			ft_putstr_fd(env->key, fd);
			ft_putchar_fd('=', fd);
			ft_putstr_fd(env->value, fd);
			ft_putchar_fd('\n', fd);
		}
		env = env->next;
	}
	return (0);
}
