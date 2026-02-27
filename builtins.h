#ifndef BUILTINS_H
# define BUILTINS_H

# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include <stdio.h>
# include <sys/wait.h> //new
# include <sys/types.h> //new
# include <errno.h> //new
# include <sys/stat.h> //new
# include <signal.h> //new
# include <readline/readline.h> //new


# define MAXPATH 4096

volatile sig_atomic_t g_lastsig = 0; //new

typedef struct s_env
{
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct s_shell
{
	t_env	*env;
	int		exitstatus; //of the last executed command
}	t_shell;

//-----------from parser-----------
typedef struct s_command
{
    char    **args;        // argv
    int     input_fd;      // already set (STDIN or opened file / heredoc pipe)
    int     output_fd;     // already set (STDOUT or opened file)
}   t_command;

typedef struct s_pipeline
{
    t_command   *commands;      // array: commands[i]
    int         num_commands;
}   t_pipeline;


void	ft_putstr_fd(char *s, int fd);
void	ft_putchar_fd(char c, int fd);
int		builtinenv(char **argv, t_env *env, int fd);
int		builtinecho(char **args, int fd);
int		builtinpwd(int fd);
int		builtincd(char **args, t_env **env, int fd);
void	errormsg(const char *cmd, const char *msg, int fd);
int		ft_strcmp(char *s1, char *s2);
char	*ft_strdup(char *src);
//new
void 	addnode(t_env **env, t_env *node);
t_env 	*newenv(const char *key, const char *value);
t_env	*findenv(t_env *env, const char	*key);
char	*ft_strchr(const char *s, int c);
char	*ft_substr(char const *s, unsigned int start, size_t len);
int		builtinexport(char **args, t_env **env, int fd);
int		builtinunset(char **args, t_env **env, int fd);
int 	valid_identifier(char *str); //change name
int		builtinexit(char **args, int laststatus, int fd);
int		executepipeline(t_shell *shellstate, t_pipeline *pl);
int	    runbuiltinchild(t_shell *shellstate, char **argv); // returns exit code
int	    isbuiltin(char *cmd);
void	executecmd(t_shell *sh, char **argv); // calls execve, then exit
char	*ft_strjoin(char const *s1, char const *s2);
void	free_tab(char **tab);
char	*find_path(char **envp, char *command);
char	**ft_split(char const *s, char c);
char	**envtoenvp(t_env *env);
char	*joinkeyvalue(const char *key, const char *value);
int	    envcount(t_env *env);
int     executesinglecmd(t_shell *shellstate, t_command *cmd);
int     dispatcherexecute(t_shell *shellstate, t_pipeline *pl);
int     convertstatus(int stat);
void	setup_signals_child(void);
void	installsig(void);


#endif