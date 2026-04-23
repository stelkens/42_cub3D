/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/15 15:49:01 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 14:59:48 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

/*copies map parts from the read line and adds the new line
without the '\n' character to it*/
static void	extend_map(char **map, int count, char *line, t_data *data)
{
	char	**tmp;
	char	*new_line;
	int		i;

	tmp = malloc(sizeof(char *) * (count + 2));
	if (!tmp)
		clear_data(data, ERR_MALLOC);
	i = -1;
	while (++i < count)
		tmp[i] = map[i];
	new_line = ft_strchr(line, '\n');
	if (new_line)
		*new_line = '\0';
	tmp[i] = line;
	tmp [i + 1] = NULL;
	free(data->map);
	data->map = tmp;
}

/*checks if a player is in the map and
adds the position to the structs. Error
if no or multiple player are in the map*/
static void	check_player(t_data *data)
{
	int		i;
	int		j;
	int		found;
	char	**map;

	i = -1;
	found = 0;
	map = data->map;
	while (map[++i])
	{
		if (found_p(data, map[i], i, found))
		{
			found = 1;
			j = 0;
			while (map[i][j])
			{
				if (map[i][j] == 'N' || map[i][j] == 'S' || map[i][j] == 'E'
					|| map[i][j] == 'W')
					data->p_pos_j = j;
				++j;
			}
		}
	}
	if (!found)
		clear_data(data, "No player in map\n");
}

/*checks if map is surounded by walls and not leaking.
Error if map is open or if there is a hole in the map*/
static void	check_map(t_data *data)
{
	int		i;
	int		j;
	char	**cp_map;

	data->cp_map = ft_strdup_ary((const char **)data->map);
	if (!data->cp_map)
		clear_data(data, ERR_MALLOC);
	cp_map = data->cp_map;
	i = -1;
	while (cp_map[++i])
	{
		if (ft_strchr(cp_map[i], '0') || i == data->p_pos_i)
		{
			j = 0;
			while (cp_map[i][j])
			{
				if (cp_map[i][j] == '0' || ft_strchr("NEWS", cp_map[i][j]))
					is_open(data, cp_map, i, j);
				++j;
			}
		}
	}
	ft_free_array(&data->cp_map);
	data->cp_map = NULL;
}

/*copies line by line in data->map, so that the map is safed as
char** without '\n' characters. If empty line or wrong character
in map exit on error */
static void	parse_map(t_data *data)
{
	int		count;

	count = 0;
	while (data->tmp_line && map_content(data, data->tmp_line))
	{
		extend_map(data->map, count, data->tmp_line, data);
		count++;
		data->tmp_line = get_next_line(data->parsing_fd);
	}
	data->map_hight = count;
	if (data->tmp_line)
		clear_data(data, "Empty line in map or line after map\n");
	check_player(data);
	check_map(data);
	data->finish_parsing = 1;
}

/*checks if all textures and colors are parsed. If so
it jumps over spaces and \n until it findes the line
where the map should start and calls parse_map function*/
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
				parse_map(data);
		}
		if (!data->finish_parsing)
			clear_data(data, "Map is missing\n");
	}
}
