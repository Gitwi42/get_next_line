/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhinojos <mhinojos@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 12:31:46 by mhinojos          #+#    #+#             */
/*   Updated: 2026/11/05 11:25:03 by mhinojos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

char	*gnl_strcopy(char *dest, char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
	{
		dest[i] = str[i];
		i++;
	}
	dest[i] = '\0';
	return (dest);
}

char	*updatestock(char **stock, size_t i)
{
	char	*stash;
	size_t	j;

	j = 0;
	stash = (char *)malloc (sizeof (char) * gnl_strlen(*stock) + 1);
	if (!stash)
		return (freenreturn(&*stock));
	stash = gnl_strcopy(stash, *stock);
	free(*stock);
	*stock = (char *)malloc(sizeof (char) * (gnl_strlen(stash) - i) + 1);
	if (!*stock)
		return (freenreturn(&stash));
	j = 0;
	while (stash[i])
		(*stock)[j++] = stash[i++];
	(*stock)[j] = '\0';
	free(stash);
	return (*stock);
}

char	*extractline(char **stock)
{
	size_t	i;
	char	*line;

	if (!*stock || !(*stock)[0])
		return (freenreturn(&*stock));
	i = 0;
	while ((*stock)[i] && (*stock)[i] != '\n')
		i++;
	line = (char *)malloc (sizeof (char) * (i + 2));
	if (!line)
		return (freenreturn(&*stock));
	i = 0;
	while ((*stock)[i] && (*stock)[i] != '\n')
	{
		line[i] = (*stock)[i];
		i++;
	}
	if ((*stock)[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	*stock = updatestock(&*stock, i);
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stock;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stock = fillstock(fd, stock);
	if (!stock)
		return (NULL);
	return (extractline(&stock));
}
