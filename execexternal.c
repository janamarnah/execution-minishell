#include "builtins.h"

static int  isdirectory(const char *path)
{
    struct stat infofile;
    if (stat(path, &infofile) == 0 && S_ISDIR(infofile.st_mode))
        return (1);
    return (0);
}

static void cmdnotfound(const char *cmd)
{
    ft_putstr_fd("minishell: ", 2);
    ft_putstr_fd((char *)cmd, 2);
    ft_putstr_fd(": command not found\n", 2);
    exit (127);
}

static void execvefail(const char *cmd)
{
    ft_putstr_fd("minishell: ", 2);
    perror(cmd);
    if (errno == EACCES)
        exit (126);
    exit (127);
}

void	executecmd(t_shell *shellstate, char **argv)
{
    char    **envp;
    char    *path;

    if (!argv || !argv[0])
        exit (0);
    envp = envtoenvp(shellstate->env);
    if (!envp)
        exit(1);
    path = find_path(envp, argv[0]);
    if (!path)
    {
        free_tab(envp);
        cmdnotfound(argv[0]);
    }
    if (isdirectory(path))
    {
        free(path);
        free_tab(envp);
        errormsg(path, ": is a directory\n", 2);
        exit (126);
    }
    execve(path, argv, envp);
    free(path);
    free_tab(envp);
    execvefail(argv[0]);
}
