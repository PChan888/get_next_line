/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: kaichan <kaichan@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/19 20:33:36 by kaichan           #+#    #+#             */
/*   Updated: 2025/11/19 22:31:11 by kaichan          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*read_and_append(int fd, char *stash, int *newline_found)
{
	char	*buffer;
	ssize_t	size;

	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	size = read(fd, buffer, BUFFER_SIZE);
	if (size < 0)
	{
		free(stash);
		free(buffer);
		return (NULL);
	}
	if (size == 0)
	{
		free(buffer);
		*newline_found = 1;
		return (stash);
	}
	buffer[size] = '\0';
	stash = ft_strjoin(stash, buffer);
	free(buffer);
	if (stash && ft_strchr(stash, '\n'))
		*newline_found = 1;
	return (stash);
}

char	*read_file(int fd, char *stash)
{
	int		newline_found;
	char	*new_stash;

	if (stash && ft_strchr(stash, '\n'))
		return (stash);
	newline_found = 0;
	while (!newline_found)
	{
		new_stash = read_and_append(fd, stash, &newline_found);
		if (!new_stash && !stash)
			return (NULL);
		stash = new_stash;
		if (!stash)
			return (NULL);
	}
	return (stash);
}

char	*ft_get_line(char *stash)
{
	char	*line;
	int		i;
	int		len;

	if (!stash || stash[0] == '\0')
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	len = i;
	if (stash[i] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

char	*ft_clean_line(char *stash, int i)
{
	int		j;
	char	*new_stash;

	j = 0;
	if (!stash)
		return (NULL);
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	new_stash = malloc(ft_strlen(stash) - i + 1);
	if (!new_stash)
	{
		free(stash);
		return (NULL);
	}
	i++;
	while (stash[i])
		new_stash[j++] = stash[i++];
	new_stash[j] = '\0';
	free(stash);
	return (new_stash);
}

char	*get_next_line(int fd)
{
	static char	*stash[1024];
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash[fd] = read_file(fd, stash[fd]);
	if (!stash[fd])
		return (NULL);
	line = ft_get_line(stash[fd]);
	stash[fd] = ft_clean_line(stash[fd], 0);
	return (line);
}

// int	main(void)
// {
// 	int fd;
// 	char *read;
// 	int i;

// 	fd = open("test.txt", O_RDONLY);
// 	if (fd < 0)
// 		return (1);
// 	i = 1;
// 	while (i)
// 	{
// 		read = get_next_line(fd);
// 		if (!read)
// 			break ;
// 		printf("test %d: %s \n", i, read);
// 		free(read);
// 		i++;
// 	}
// 	close(fd);
// 	return (0);
// }