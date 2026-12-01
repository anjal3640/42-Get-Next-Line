/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ankadava <ankadava@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 08:57:55 by ankadava          #+#    #+#             */
/*   Updated: 2026/12/01 11:08:46 by ankadava         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	static char	*saved;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	saved = read_save(fd, saved);
	if (!saved)
		return (NULL);
	line = get_line(saved);
	if (!line)
	{
		saved = NULL;
		return (NULL);
	}
	saved = update_saved(saved);
	if (!saved)
	{
		free(line);
		return (NULL);
	}
	return (line);
}
