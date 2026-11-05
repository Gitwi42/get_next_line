/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhinojos <mhinojos@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/04 12:31:37 by mhinojos          #+#    #+#             */
/*   Updated: 2026/11/05 11:24:03 by mhinojos         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
# include <stddef.h>

char	*get_next_line(int fd);
char	*extractline(char **stock);
char	*gnl_strcopy(char *dest, char *str);
char	*fillstock(int fd, char *stock);
char	*gnl_strjoin(char *left, char *right);
char	*freenreturn(char **str);
size_t	gnl_strlen(char *str);
size_t	checkifline(char *str);

#endif