#include "builtins.h"

int	builtinpwd(int fd)
{
	char	str[PATH_MAX];

	if (getcwd(str, PATH_MAX) == NULL)
	{
		errormsg("pwd", "No such file or directory", fd);
		return (1);
	}
	ft_putstr_fd(str, fd);
	ft_putchar_fd('\n', fd);
	return (0);
}
