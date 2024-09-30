/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipex.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 10:58:33 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/09/17 10:59:21 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PIPEX_H
# define PIPEX_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>
# include <stdio.h>
# include <sys/wait.h>
# include <sys/types.h>
# include <string.h>
# include <errno.h>

# define READ 0
# define WRITE 1

# define STDIN 0
# define STDOUT 1

typedef struct s_file
{
	char	*name;
	int		fd;
}	t_file;

typedef struct s_pipex
{
	t_file	infile;
	t_file	outfile;
	char	**path;
	char	*cmd[2];
	pid_t	pid[2];
	int		pipe[2];
}	t_pipex;

char	**make_cmds(char *cmds_raw, char **envp);
int		ft_exec(t_pipex *pipex, char *cmds_raw, char **envp);
void	ft_path(t_pipex *pipex, char **envp);
int		ft_init(t_pipex *pipex, char **argv);

char	**ft_split(char const *s, char c);

size_t	ft_strlen(const char *s);
void	ft_bzero(void *s, size_t n);
int		ft_strncmp(const char *s1, const char *s2, size_t n);
char	*ft_strjoin(char const *s1, char const *s2);
void	*ft_memcpy(void *dest, const void *src, size_t n);

void	ft_free_taab(char **tab);
char	*ft_strdup(const char *s);
void	ft_close(int *fd);
void	destroy_pipex(t_pipex *pipex);

int		ft_children_read(t_pipex *pipex, char **envp);
int		ft_children_write(t_pipex *pipex, char **envp);
int		ft_pipe(t_pipex *pipex, char **envp);

#endif