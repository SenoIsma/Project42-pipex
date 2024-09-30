/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_bis.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ibouhlel <ibouhlel@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/09/17 08:59:15 by ibouhlel          #+#    #+#             */
/*   Updated: 2024/09/17 10:58:11 by ibouhlel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "pipex.h"

void	ft_free_taab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
	tab = NULL;
}

char	*ft_strdup(const char *s)
{
	size_t	i;
	char	*dup;

	i = ft_strlen(s);
	dup = malloc(sizeof(char) * (i + 1));
	if (dup == NULL)
		return (NULL);
	ft_memcpy(dup, s, i + 1);
	return (dup);
}

void	ft_close(int *fd)
{
	if (*fd != -1)
	{
		close(*fd);
	}
	*fd = -1;
}

void	destroy_pipex(t_pipex *pipex)
{
	int	i;

	i = 0;
	if (pipex->path)
	{
		i = 0;
		while (pipex->path[i])
		{
			free(pipex->path[i]);
			i++;
		}
		free(pipex->path);
		pipex->path = NULL;
	}
}
