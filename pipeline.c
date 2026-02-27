#include "builtins.h"
int valid_identifier(char *str);
	//returns one if valid and zero if not

int  convertstatus(int stat)
{
	if (WIFEXITED(stat))
		return (WEXITSTATUS(stat));
	if (WIFSIGNALED(stat))
		return (128 + (WTERMSIG(stat)));
	return (1);
}

static void	closefds(int *fd)
{
	if (fd && *fd >= 0)
	{
		close(*fd);
		*fd = -1;
	}
}

static void	childproc(int previousread, int hasnext, int pipefd[2], t_command *cmd)
{
	if (cmd->input_fd != STDIN_FILENO)
		dup2(cmd->input_fd, STDIN_FILENO);
	else if (previousread != -1)
		dup2(previousread, STDIN_FILENO);
	if (cmd->output_fd != STDOUT_FILENO)
		dup2(cmd->output_fd, STDOUT_FILENO);
	else if (hasnext)
		dup2(pipefd[1], STDOUT_FILENO);
	if (previousread != -1)
		close(previousread);
	if (hasnext)
	{
		close(pipefd[0]);
		close(pipefd[1]);
	}
	if (cmd->input_fd != STDIN_FILENO)
		close(cmd->input_fd);
	if (cmd->output_fd != STDOUT_FILENO)
		close(cmd->output_fd);
}

int	executepipeline(t_shell *shellstate, t_pipeline *pl)
{
	pid_t	*pid;
	int		pipefd[2];
	int		rawst;
	int		i;
	int		returnst;
	int		previousread;

	if (!shellstate)
    	return (1);
	if (!pl || pl->num_commands <= 0 || !pl->commands)
		return (shellstate->exitstatus = 1, 1);

	returnst = 0;
	i = 0;
	previousread = -1;
	pid = (pid_t *)malloc(sizeof(pid_t) * pl->num_commands);
	if (!pid)
		return (shellstate->exitstatus = 1, 1);
	while (i < pl->num_commands)
	{
		int	hasnext;

		hasnext = i < pl->num_commands - 1;
		if (hasnext) //create a pipe
		{
			if (pipe(pipefd) == -1) //failed
			{
				closefds(&previousread);
				free(pid);
				return (shellstate->exitstatus = 1, 1);
			}
		}
		pid[i] = fork();
		if (pid[i] == -1) //fork failed
		{
			if (hasnext) //close the pipe ends we created 
			{
				close(pipefd[0]);
				close(pipefd[1]);
			}
			closefds(&previousread);
			free(pid);
			return (shellstate->exitstatus = 1, 1);
		}
		if (pid[i] == 0)
		{
			setup_signals_child();
			childproc(previousread, hasnext, pipefd, &pl->commands[i]);
			if (!pl->commands[i].args || !pl->commands[i].args[0])
				exit(0);
			if (isbuiltin(pl->commands[i].args[0]))
				exit(runbuiltinchild(shellstate, pl->commands[i].args));
			exec_external(shellstate, pl->commands[i].args); //func name
			exit(127);
		}
		closefds(&previousread);
		if (hasnext)
		{
			close(pipefd[1]);
			previousread = pipefd[0];
		}
		if (pl->commands[i].input_fd != STDIN_FILENO)
			closefds(&pl->commands[i].input_fd); //same as close but safer || ask
		if (pl->commands[i].output_fd != STDOUT_FILENO)
			closefds(&pl->commands[i].output_fd); //same as close but safer || ask
		i++;
	}
	i = 0;
	while (i < pl->num_commands)
	{
		if (waitpid(pid[i], &rawst, 0) != -1)
		{
			if (i == pl->num_commands - 1)
				returnst = convertstatus(rawst);
		}
		i++;
	}
	free(pid);
	shellstate->exitstatus = returnst;
	return (returnst);
}
