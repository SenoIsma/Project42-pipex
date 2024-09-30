/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 10:34:04 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/09/30 08:05:29 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

int	ft_children_read(t_pipex *pipex, char **envp)
{
	int	ret;

	pipex->pid[0] = fork();
	if (pipex->pid[0] == -1)
		return (write(2, "Error : fork\n", 13), EXIT_FAILURE);
	if (pipex->pid[0] == 0)
	{
		close(pipex->pipe[READ]);
		pipex->infile.fd = open(pipex->infile.name, O_RDONLY);
		if (pipex->infile.fd == -1)
			return (write(2, "Error : infile\n", 15), EXIT_FAILURE);
		ret = dup2(pipex->infile.fd, STDIN);
		if (ret == -1)
			return (close(pipex->infile.fd), \
			write(2, "Error : dup2\n", 13), EXIT_FAILURE);
		close(pipex->infile.fd);
		ret = dup2(pipex->pipe[WRITE], STDOUT);
		if (ret == -1)
			return (write(2, "Error : dup2\n", 13), EXIT_FAILURE);
		close(pipex->pipe[WRITE]);
		ret = ft_exec(pipex, pipex->cmd[0], envp);
		if (ret == EXIT_FAILURE)
			return (EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	ft_children_write(t_pipex *pipex, char **envp)
{
	int	ret;

	pipex->pid[1] = fork();
	if (pipex->pid[1] == -1)
		return (write(2, "Error : fork\n", 14), EXIT_FAILURE);
	if (pipex->pid[1] == 0)
	{
		close(pipex->pipe[WRITE]);
		pipex->outfile.fd = open(pipex->outfile.name, O_CREAT | O_WRONLY, 0644);
		if (pipex->outfile.fd == -1)
			return (write(2, "Error : outfile\n", 17), EXIT_FAILURE);
		ret = dup2(pipex->outfile.fd, STDOUT);
		if (ret == -1)
			return (close(pipex->outfile.fd), \
			write(2, "Error : dup2\n", 14), EXIT_FAILURE);
		close(pipex->outfile.fd);
		ret = dup2(pipex->pipe[READ], STDIN);
		if (ret == -1)
			return (write(2, "Error : dup2\n", 14), EXIT_FAILURE);
		close(pipex->pipe[READ]);
		ret = ft_exec(pipex, pipex->cmd[1], envp);
		if (ret == EXIT_FAILURE)
			return (write(2, "Command not found\n", 19), EXIT_FAILURE);
	}
	return (EXIT_SUCCESS);
}

int	ft_pipe(t_pipex *pipex, char **envp)
{
	int	ret;
	int	status;

	ret = pipe(pipex->pipe);
	if (ret == -1)
		return (write(2, "Error : pipe\n", 14), EXIT_FAILURE);
	if (ft_children_read(pipex, envp) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	if (ft_children_write(pipex, envp) == EXIT_FAILURE)
		return (EXIT_FAILURE);
	close(pipex->pipe[READ]);
	close(pipex->pipe[WRITE]);
	waitpid(pipex->pid[0], &status, 0);
	waitpid(pipex->pid[1], &status, 0);
	return (EXIT_SUCCESS);
}
