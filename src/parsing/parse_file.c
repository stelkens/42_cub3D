/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 11:34:31 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/17 11:53:03 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

/*checks if a path follows the direction typ identifiere
and copies path in struct*/
static void	typ_dir_init(char **data_tex, char *line, t_data *data)
{
	size_t	i;
	char	*texture;

	if (*data_tex)
		clear_data (data, ERR_DOUBLE_IN);
	while (*line == ' ')
		++line;
	i = 0;
	if (!ft_strncmp(line, "./", 2))
	{
		while (line[i] && (line[i] != ' ' || line[i] != '\n'))
			++i;
		texture = malloc(i + 1);
		if (!texture)
			clear_data(data, ERR_MALLOC);
		ft_strlcpy(texture, line, i);
		*data_tex = texture;
	}
	else
		clear_data(data, "A texture identifiere must be followed be a path\n");
}

/*checks type identifier. If correct, jumps over type i
and send all data to typ_dir_init function*/
static void	parse_texture(t_data *data, char *line)
{
	if (!ft_strncmp("NO ", line, 3))
		typ_dir_init(&data->texture_n, line + 3, data);
	else if (!ft_strncmp("WE ", line, 3))
		typ_dir_init(&data->texture_w, line + 3, data);
	else if (!ft_strncmp("SO ", line, 3))
		typ_dir_init(&data->texture_s, line + 3, data);
	else if (!ft_strncmp("EA ", line, 3))
		typ_dir_init(&data->texture_e, line + 3, data);
	else if (data->parsing_color < 2)
		clear_data(data, "Ceiling or Floor color is missing\n");
	else
		clear_data(data, ERR_WRONG_TYP);
}

/*jumps over type identifier. Checks if format is "R,G,B" and
if the color range is correct*/
static void	check_color(t_data *data, char *input)
{
	int		num;
	int		j;
	char	*line;

	line = input;
	j = 0;
	while (*line == ' ')
		line++;
	while (ft_isdigit(*line))
	{
		num = ft_atoi(line);
		if (num < 0 || num > 255)
			clear_data(data, ERR_COLOR_R);
		while (ft_isdigit(*line))
			++line;
		if (*line == ',')
			++line;
		++j;
	}
	while (*line == ' ')
		++line;
	if (j != 3 || (*line && *line != '\n'))
		clear_data(data, "Color format must be R,G,B\n");
}

static void	parse_color(t_data *data, char *line, char typ)
{
	int		num[3];
	int		result;
	int		j;

	j = -1;
	if ((typ == 'F' && data->color_f) || (typ == 'C' && data->color_c))
		clear_data(data, ERR_DOUBLE_IN);
	check_color(data, line);
	while (*line && ++j < 3)
	{
		num[j] = ft_atoi(line);
		while (*line == ' ')
			line++;
		while (ft_isdigit(*line))
			line++;
		line++;
	}
	result = (num[0] << 16) | (num[1] << 8) | num [2];
	if (typ == 'F')
		data->color_f = result;
	else
		data->color_c = result;
	data->parsing_color ++;
}

void	parse_line(char *line, t_data *data)
{
	int	i;

	i = 0;
	prep_map_parse(data, line);
	if (!data->finish_parsing)
	{
		while (line[i] && line[i] == ' ')
			i++;
		if (line[i] && line[i] == '\n')
			return ;
		if (line[i])
		{
			if (line[i] == 'F' || line[i] == 'C')
			{
				if ((line[i + 1] && line[i + 1] != ' ') || !line[i + 1])
					clear_data(data, ERR_WRONG_TYP);
				parse_color(data, line + i + 1, line[i]);
			}
			else
				parse_texture(data, line + i);
		}
	}
}
