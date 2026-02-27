#include "builtins.h"

static	int	isnumeric(const char *args)
{
	int	i;

	if (!args || !args[0])
		return (0);
	i = 0;
	if (args[i] == '+' || args[i] == '-')
		i++;
	if (!args[i])
		return (0);
	while (args[i])
	{
		if (args[i] < '0' || args[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static long long	ft_atolong(const char *nptr)
{
	int					i;
	long long			c;
	int					sign;
	char				*str;

	i = 0;
	c = 0;
	sign = 1;
	str = (char *)nptr;
	while (str[i] == ' ' || str[i] == '\t' || str[i] == '\r'
		|| str[i] == '\n' || str[i] == '\v' || str[i] == '\f')
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			sign = sign * -1;
		i++;
	}
	while (str[i] <= '9' && str[i] >= '0')
	{
		c = c * 10 + (str[i] - 48);
		i++;
	}
	return (c * sign);
}

int	builtinexit(char **args, int laststatus, int fd)
{
	long long	N;

	ft_putstr_fd("exit\n", fd);
	if (!args[1])
		exit(laststatus);
	if (!isnumeric(args[1]))
	{
		ft_putstr_fd("exit: ", fd);
		ft_putstr_fd(args[1], fd);
		ft_putstr_fd(": numeric argument required\n", fd);
		exit(2);
	}
	if (args[2])
	{
		ft_putstr_fd("exit: too many arguments\n", fd);
		return (1);
	}
	N = ft_atolong(args[1]);
	exit((unsigned int)N);
}
