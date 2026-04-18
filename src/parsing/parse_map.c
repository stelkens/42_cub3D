/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 15:49:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/18 10:28:52 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

// baue ein char** aus map
// flood fill. kein 0 oder player darf ' ' oder '\n' oder '\0' bruehen (keine offene karte)

/*checks if all textures and colors are parsed. If so
it jumps over spaces and \n until it findes the line
where the map should start*/
void	prep_map_parse(t_data *data, char *line)
{
	int	i;

	if (data->color_c && data->color_f
		&& data->texture_e && data->texture_n
		&& data->texture_s && data->texture_w)
	{
		while (line && !data->finish_parsing)
		{
			i = 0;
			while (line[i] && line[i] == ' ')
				i++;
			if (line[i] && line[i] == '\n')
			{
				free(line);
				data->tmp_line = get_next_line(data->parsing_fd);
				line = data->tmp_line;
			}
			else if (line[i])
				parse_map(data, line);
		}
		if (!data->finish_parsing)
			clear_data(data, "Map is missing\n");
	}
}

/*copies the map in one string and returns how many
line where read*/
static int	str_map(t_data *data, char *line)
{
	char	*tmp;
	int		map_size;

	tmp = NULL;
	map_size = 0;
	while (line && map_content(data, line))
	{
		tmp = ft_strjoin(data->str_map, line);
		if (!tmp)
		{
			free(data->str_map);
			clear_data(data, ERR_MALLOC);
		}
		free(data->str_map);
		data->str_map = tmp;
		free(line);
		data->tmp_line = get_next_line(data->parsing_fd);
		line = data->tmp_line;
		++map_size;
	}
	free(line);
	data->tmp_line = get_next_line(data->parsing_fd);
	if (data->tmp_line)
		clear_data(data, "Empty line in map or line after map\n");
	return (map_size);
}

void	parse_map(t_data *data, char *line)
{
	int	map_size;

	map_size = str_map(data, line);
	//data->map = malloc((map_size + 1) * sizeof(char *));
	printf("map size: %d\n", map_size);
	data->finish_parsing = 1;
}
