#include "builtins.h"

static int	isbulitinparent(char *cmd)
{
	if (!cmd)
		return (0);
	return (ft_strcmp(cmd, "cd") == 0 || ft_strcmp(cmd, "exit") == 0 
			|| ft_strcmp(cmd, "unset") == 0 || ft_strcmp(cmd, "export") == 0);
}
static int	redirectionsparent(t_command *cmd, int *savein, int *saveout)
{
	savein = dup(STDIN_FILENO);
	saveout = dup(STDOUT_FILENO);
	if (*savein < 0 || *saveout < 0)
		return (1);
	if (cmd->input_fd != STDIN_FILENO)
		if (dup2(cmd->input_fd, STDIN_FILENO) < 0)
			return (1);
	if (cmd->output_fd != STDOUT_FILENO)
		if (dup2(cmd->output_fd, STDOUT_FILENO) < 0)
			return (1);
	return (0);
}

static void	storeoriginale(t_command *cmd, int *savein, int *saveout)
{
	if (savein >= 0)
	{
		dup2(savein, STDIN_FILENO);
		close(savein);
	}
	if (saveout >= 0)
	{
		dup2(saveout, STDOUT_FILENO);
		close(saveout);
	}
	if (cmd->input_fd != STDIN_FILENO)
		close(cmd->input_fd);
	if (cmd->output_fd != STDOUT_FILENO)
		close(cmd->output_fd);
}

static int	runbuiltinparet(t_shell *shellstate, t_command *cmd)
{
	int		fd;
	char	**argv;

	argv = cmd->args;
	fd = STDOUT_FILENO;
	if (!ft_strcmp(argv[0], "echo"))
		return (builtinecho(argv, fd));
	if (!ft_strcmp(argv[0], "cd"))
		return (builtincd(argv, &shellstate->env, fd));
	if (!ft_strcmp(argv[0], "env"))
		return (builtinenv(argv, shellstate->env, fd));
	if (!ft_strcmp(argv[0], "exit"))
		return (builtinexit(argv,shellstate->exitstatus, fd));
	if (!ft_strcmp(argv[0], "export"))
		return (builtinexport(argv, &shellstate->env, fd));
	if (!ft_strcmp(argv[0], "pwd"))
		return (builtinpwd(fd));
	if (!ft_strcmp(argv[0], "unset"))
		return (builtinunset(argv, &shellstate->env, fd));
	return (1);
}

int executesinglecmd(t_shell *shellstate, t_command *cmd)
{
	pid_t	pid;
	int		rawstat;
	int		savein;
	int		saveout;

	savein = -1;
	saveout = -1;
	if (!cmd || !cmd->args || !cmd->args[0])
		return (shellstate->exitstatus = 0, 0);
	if (isbuiltin(cmd->args[0]) && isbulitinparent(cmd->args[0]))
	{
		if (redirectionsparent(cmd, &savein, &saveout) == 1)
				return (shellstate->exitstatus = 1, 1);
		shellstate->exitstatus = runbuiltinparet(shellstate, cmd);
		storeoriginale(cmd, &savein, &saveout);
		return (shellstate->exitstatus);
	}
	pid = fork();
	if (pid == -1)
		return (shellstate->exitstatus = 1, 1);
	if (pid == 0)
	{
		setup_signals_child();
		if (cmd->input_fd != STDIN_FILENO)
			dup2(cmd->input_fd, STDIN_FILENO);
		if (cmd->output_fd != STDOUT_FILENO)
			dup2(cmd->output_fd, STDOUT_FILENO);
		if (cmd->input_fd != STDIN_FILENO)
			close(cmd->input_fd);
		if (cmd->output_fd != STDOUT_FILENO)
			close(cmd->output_fd);
		if (isbuiltin(cmd->args[0]))
			exit(runbuiltinchild(shellstate, cmd->args));
		executecmd(shellstate, cmd->args);
		exit(127);
	}
	if (cmd->input_fd != STDIN_FILENO)
		close(cmd->input_fd);
	if (cmd->output_fd != STDOUT_FILENO)
		close(cmd->output_fd);
	waitpid(pid, &rawstat, 0);
	shellstate->exitstatus = convertstatus(rawstat);
	return (shellstate->exitstatus);
}
