/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 11:34:41 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/18 08:58:23 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

static void	error_msg(char *msg, t_data *data)
{
	if (msg && *msg)
	{
		ft_putstr_fd("Error\n", 2);
		ft_putstr_fd(msg, 2);
	}
	if (data->tmp_line)
	{
		ft_putstr_fd("\tError in line -> ", 2);
		ft_putstr_fd(data->tmp_line, 2);
		if (!ft_strchr(data->tmp_line, '\n'))
			ft_putstr_fd("\n", 2);
	}
}

void	clear_data(t_data *data, char *msg)
{
	error_msg(msg, data);
	if (data->tmp_line)
		free(data->tmp_line);
	if (data->parsing_fd >= 0)
		close(data->parsing_fd);
	free(data->texture_e);
	free(data->texture_s);
	free(data->texture_w);
	free(data->texture_n);
	free(data->str_map);
	if (data->map)
		ft_free_array(&data->map);
	exit (EXIT_FAILURE);
}

void	arg_check(int argc, char **argv, t_data *data)
{
	char	*p;

	if (argc != 2)
		clear_data(data, "Wrong number of arguments\n");
	p = ft_strrchr(argv[1], '.');
	if (!p || ft_strcmp(".cub", p))
		clear_data(data, "Fist argument must be <file>.cub\n");
}

void	check_file(char *file, t_data *data)
{
	data->parsing_fd = open(file, O_RDONLY);
	if (data->parsing_fd == -1)
		clear_data(data, "File doen't open\n");
	data->tmp_line = get_next_line(data->parsing_fd);
	while (data->tmp_line && !data->finish_parsing)
	{
		parse_line(data->tmp_line, data);
		free(data->tmp_line);
		data->tmp_line = NULL;
		data->tmp_line = get_next_line(data->parsing_fd);
		if (!data->tmp_line)
		{
			if (data->finish_parsing == 0)
				clear_data(data, "Informations in file are missing\n");
			else
				return ;
		}
	}
	return ;
}
