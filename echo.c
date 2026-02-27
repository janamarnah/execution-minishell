#include "builtins.h"

static int	handlen(char *str)
{
	int	i;

	i = 1;
	while(str[i] == 'n')
		i++;
	if (!str)
		return (1);
	return (0);
}

int	builtinecho(char **args, int fd)
{
	int	i;
	int	flag;

	flag = 0;
	i = 0;
	while(args[i] && handlen(args[i]))
	{
		flag = 1;
		i++;
	}
	while(args[i])
	{
		ft_putstr_fd(args[i], fd);
		if (args [i + 1])
			ft_putchar_fd(' ', fd);
		i++;
	}
	if (!flag)
		ft_putchar_fd('\n', fd);
	return (0);
}
