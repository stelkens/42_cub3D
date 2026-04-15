/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 09:01:31 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/15 14:57:44 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static char	*read_join(int fd, char *all)
{
	char	buffer[BUFFER_SIZE + 1];
	int		bytes;
	char	*tmp;

	bytes = 1;
	while (!ft_strchr(all, '\n') && bytes > 0)
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (free(all), NULL);
		buffer[bytes] = '\0';
		tmp = ft_strjoin(all, buffer);
		if (!tmp)
			return (free(all), NULL);
		free(all);
		all = tmp;
	}
	return (all);
}

static char	*extract_line(char *all)
{
	char	*line;
	int		i;

	if (!all || !all[0])
		return (NULL);
	i = 0;
	while (all[i] && all[i] != '\n')
		i++;
	line = malloc(i + (all[i] == '\n') + 1);
	if (!line)
		return (free(all), NULL);
	i = 0;
	while (all[i] && all[i] != '\n')
	{
		line[i] = all[i];
		i++;
	}
	if (all[i] == '\n')
		line[i++] = '\n';
	line[i] = '\0';
	return (line);
}

static char	*reset_all(char *all)
{
	char	*new;
	int		i;
	int		j;

	i = 0;
	while (all[i] && all[i] != '\n')
		i++;
	if (!all[i])
		return (free(all), NULL);
	new = malloc(ft_strlen(all) - i + 1);
	if (!new)
		return (free(all), NULL);
	i++;
	j = 0;
	while (all[i])
		new[j++] = all[i++];
	new[j] = '\0';
	free(all);
	return (new);
}

char	*get_next_line(int fd)
{
	static char	*all;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	all = read_join(fd, all);
	if (!all)
		return (NULL);
	line = extract_line(all);
	all = reset_all(all);
	if (!line)
	{
		free(all);
		all = NULL;
	}
	return (line);
}
