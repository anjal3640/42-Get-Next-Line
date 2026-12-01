/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ankadava <ankadava@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 08:57:51 by ankadava          #+#    #+#             */
/*   Updated: 2026/12/01 12:40:09 by ankadava         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*read_save(int fd, char *saved)
{
	char	*buffer;
	int		bytes_read;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (free(saved), NULL);
	bytes_read = 1;
	while (!ft_strchr(saved, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read < 0)
			return (free(buffer), free(saved), NULL);
		if (bytes_read == 0)
			break ;
		buffer[bytes_read] = '\0';
		saved = ft_strjoin(saved, buffer);
		if (!saved)
			return (free(buffer), NULL);
	}
	free(buffer);
	if (!saved || saved[0] == '\0')
		return (free(saved), NULL);
	return (saved);
}

char	*get_line(char *saved)
{
	int		linelen;
	int		i;
	char	*line;

	linelen = 0;
	while (saved[linelen] && saved[linelen] != '\n')
		linelen++;
	if (saved[linelen] == '\n')
		linelen++;
	line = malloc(linelen + 1);
	if (!line)
		return (free(saved), NULL);
	i = 0;
	while (i < linelen)
	{
		line[i] = saved[i];
		i++;
	}
	line[i] = '\0';
	return (line);
}

char	*update_saved(char *saved)
{
	int		i;
	int		j;
	int		len;
	char	*new_saved;

	i = 0;
	while (saved[i] && saved[i] != '\n')
		i++;
	if (saved[i] == '\n')
		i++;
	len = i;
	while (saved[len])
		len++;
	new_saved = malloc(len - i + 1);
	if (!new_saved)
		return (free(saved), NULL);
	j = 0;
	while (saved[i + j])
	{
		new_saved[j] = saved[i + j];
		j++;
	}
	new_saved[j] = '\0';
	return (free(saved), new_saved);
}

char	*ft_strjoin(char *saved, char *buffer)
{
	int		i;
	int		j;
	char	*new_saved;

	i = 0;
	while (saved && saved[i])
		i++;
	j = 0;
	while (buffer[j])
		j++;
	new_saved = malloc(i + j + 1);
	if (!new_saved)
		return (free(saved), NULL);
	i = 0;
	while (saved && saved[i])
	{
		new_saved[i] = saved[i];
		i++;
	}
	j = 0;
	while (buffer[j])
		new_saved[i++] = buffer[j++];
	new_saved[i] = '\0';
	free(saved);
	return (new_saved);
}

char	*ft_strchr(char *str, int c)
{
	int	i;

	i = 0;
	if (!str)
		return (0);
	while (str[i])
	{
		if (str[i] == (char)c)
			return (&str[i]);
		i++;
	}
	return (0);
}
