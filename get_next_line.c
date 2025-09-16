/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aalsafad <aalsafad@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 17:51:48 by aalsafad          #+#    #+#             */
/*   Updated: 2025/08/27 18:32:16 by aalsafad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*set_line(char *words_holder)
{
	size_t	i;
	char	*line;

	i = 0;
	if (!words_holder[0])
		return (NULL);
	while (words_holder[i] && words_holder[i] != '\n')
		i++;
	if (words_holder[i] == '\n')
		i++;
	line = ft_substr(words_holder, 0, i);
	return (line);
}

static char	*update_words_holder(char *words_holder)
{
	size_t	i;
	char	*new_words_holder;

	i = 0;
	while (words_holder[i] && words_holder[i] != '\n')
		i++;
	if (!words_holder[i])
	{
		free(words_holder);
		return (NULL);
	}
	new_words_holder = ft_substr(words_holder, i + 1, ft_strlen(words_holder)
			- i - 1);
	free(words_holder);
	return (new_words_holder);
}

static char	*line_filler(int fd, char *words_holder)
{
	char	*buffer;
	ssize_t	bytes_read;
	char	*tmp;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	bytes_read = 1;
	while (!ft_strchr(words_holder, '\n') && bytes_read > 0)
	{
		bytes_read = read(fd, buffer, BUFFER_SIZE);
		if (bytes_read == -1)
		{
			free(buffer);
			free(words_holder);
			return (NULL);
		}
		buffer[bytes_read] = '\0';
		tmp = ft_strjoin(words_holder, buffer);
		free(words_holder);
		words_holder = tmp;
	}
	free(buffer);
	return (words_holder);
}

char	*get_next_line(int fd)
{
	static char	*words_holder;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!words_holder)
		words_holder = ft_strdup("");
	words_holder = line_filler(fd, words_holder);
	if (!words_holder)
		return (NULL);
	line = set_line(words_holder);
	words_holder = update_words_holder(words_holder);
	return (line);
}
