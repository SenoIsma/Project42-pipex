/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 08:57:23 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/09/17 10:57:55 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

char	**make_cmds(char *cmds_raw, char **envp)
{
	char	**cmds;
	char	*tmp;

	cmds = ft_split(cmds_raw, ' ');
	if (!cmds)
		return (NULL);
	if (ft_strncmp("/bin/", cmds[0], 5) == 0)
	{
		execve(cmds[0], cmds, envp);
		ft_free_taab(cmds);
		return (NULL);
	}
	else
	{
		tmp = cmds[0];
		cmds[0] = ft_strjoin("/", tmp);
		if (!cmds[0])
			return (ft_free_taab(cmds), NULL);
		free(tmp);
	}
	return (cmds);
}

int	ft_exec(t_pipex *pipex, char *cmds_raw, char **envp)
{
	int		i;
	char	**cmds;
	char	*cmd;

	i = 0;
	cmds = make_cmds(cmds_raw, envp);
	if (!cmds)
		return (write(2, "Error : make_cmds\n", 18), EXIT_FAILURE);
	while (pipex->path[i])
	{
		cmd = ft_strjoin(pipex->path[i], cmds[0]);
		if (!cmd)
			return (write(2, "Error : ft_strjoin\n", 19), EXIT_FAILURE);
		if (access(cmd, X_OK) == 0)
		{
			ft_free_taab(pipex->path);
			execve(cmd, cmds, envp);
			ft_free_taab(cmds);
			free(cmd);
			return (write(2, "Error : execve\n", 15), EXIT_FAILURE);
		}
		free(cmd);
		i++;
	}
	return (ft_free_taab(cmds), write(2, "Error\n", 7), EXIT_FAILURE);
}

void	ft_path(t_pipex *pipex, char **envp)
{
	int		i;
	char	*paths;

	i = 0;
	(void)paths;
	while (envp[i])
	{
		if (ft_strncmp("PATH=", envp[i], 5) == 0)
		{
			paths = &envp[i][5];
			break ;
		}
		i++;
	}
	pipex->path = ft_split(&envp[i][5], ':');
	if (pipex->path == NULL)
	{
		write(2, "Error : ft_split\n", 17);
		exit(EXIT_FAILURE);
	}
}

int	ft_init(t_pipex *pipex, char **argv)
{
	pipex->infile.name = argv[1];
	if (pipex->infile.name == NULL || ft_strlen(pipex->infile.name) == 0)
		return (write(2, "Error : infile\n", 14), EXIT_FAILURE);
	if (access(pipex->infile.name, R_OK) == -1)
		return (write(2, "Error : infile doesn't exist\n", 29), EXIT_FAILURE);
	pipex->cmd[0] = argv[2];
	if (pipex->cmd[0] == NULL || ft_strlen(pipex->cmd[0]) == 0)
		return (write(2, "Error : cmd1\n", 13), EXIT_FAILURE);
	pipex->cmd[1] = argv[3];
	if (pipex->cmd[1] == NULL || ft_strlen(pipex->cmd[1]) == 0)
		return (write(2, "Error : cmd2\n", 13), EXIT_FAILURE);
	pipex->outfile.name = argv[4];
	if (pipex->outfile.name == NULL || ft_strlen(pipex->outfile.name) == 0)
		return (write(2, "Error : outfile\n", 15), EXIT_FAILURE);
	return (EXIT_SUCCESS);
}

int	main(int argc, char **argv, char **envp)
{
	t_pipex	pipex;

	ft_bzero(&pipex, sizeof(t_pipex));
	if (argc != 5)
	{
		write(2, "Error : Wrong number of argument\n", 34);
		return (EXIT_FAILURE);
	}
	if (!envp)
	{
		write(2, "Error : envp doesn't exist\n", 28);
		return (EXIT_FAILURE);
	}
	ft_path(&pipex, envp);
	if (ft_init(&pipex, argv) == EXIT_FAILURE)
		return (destroy_pipex(&pipex), EXIT_FAILURE);
	if (ft_pipe(&pipex, envp) == EXIT_FAILURE)
		return (destroy_pipex(&pipex), EXIT_FAILURE);
	destroy_pipex(&pipex);
	return (EXIT_SUCCESS);
}
