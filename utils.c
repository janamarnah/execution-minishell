#include "builtins.h"

static int	ft_strlen(char *str)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
	if (str[i] == '\0')
		return (0);
}

char	*ft_strdup(char *src)
{
	int		j;
	char	*ptr;

	ptr = (char *)malloc(sizeof(char) * (ft_strlen(src) + 1));
	j = 0;
	while (src[j] != '\0')
	{
		ptr[j] = src[j];
		j++;
	}
	ptr[j] = '\0';
	return (ptr);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	count;
	int	check;

	count = 0;
	while (s1[count] != '\0' && s1[count] == s2[count])
		count++;
	check = s1[count] - s2[count];
	if (check > 0)
		return (1);
	else if (check < 0)
		return (-1);
	else
		return (0);
}

void	ft_putstr_fd(char *s, int fd)
{
	int	i;

	i = 0;
	if (!s)
		return ;
	while (s[i])
	{
		write(fd, &s[i], 1);
		i++;
	}
}

void	ft_putchar_fd(char c, int fd)
{
	write(fd, &c, 1);
}