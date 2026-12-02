/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhinojos <mhinojos@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 14:50:51 by mhinojos          #+#    #+#             */
/*   Updated: 2026/12/01 12:53:33 by mhinojos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <stdlib.h>
#include <unistd.h>

size_t	gnl_strlen(char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*freenreturn(char **str)
{
	free(*str);
	*str = NULL;
	return (NULL);
}

size_t	checkifline(char *str)
{
	size_t	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == '\n')
			return (1);
		i++;
	}
	return (0);
}

char	*gnl_strjoin(char *left, char *right)
{
	char	*joined;
	size_t	i;
	size_t	j;

	i = 0;
	if (!left)
		j = 0;
	else
		j = gnl_strlen(left);
	joined = (char *)malloc (sizeof (char) * (gnl_strlen(right) + j + 1));
	if (!joined)
		return (freenreturn(&left));
	while (left && left[i])
	{
		joined[i] = left[i];
		i++;
	}
	j = 0;
	while (right[j])
		joined[i++] = right[j++];
	joined[i] = '\0';
	free (left);
	return (joined);
}

char	*fillstock(int fd, char *stock)
{
	char	*stash;
	ssize_t	byte_read;

	stash = (char *)malloc (sizeof (char) * (BUFFER_SIZE + 1));
	if (!stash)
		return (freenreturn(&stock));
	byte_read = 1;
	while (!checkifline(stock) && byte_read > 0)
	{
		byte_read = read(fd, stash, BUFFER_SIZE);
		if (byte_read < 0)
		{
			free(stash);
			return (freenreturn(&stock));
		}
		stash[byte_read] = '\0';
		stock = gnl_strjoin(stock, stash);
		if (!stock)
			return (freenreturn(&stash));
	}
	free(stash);
	return (stock);
}
