/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 11:34:41 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 16:20:49 by tstelken         ###   ########.fr       */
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

static void	destroy_textures(t_data *data)
{
	if (data->tex_n.img)
		mlx_destroy_image(data->mlx_ptr, data->tex_n.img);
	if (data->tex_s.img)
		mlx_destroy_image(data->mlx_ptr, data->tex_s.img);
	if (data->tex_e.img)
		mlx_destroy_image(data->mlx_ptr, data->tex_e.img);
	if (data->tex_w.img)
		mlx_destroy_image(data->mlx_ptr, data->tex_w.img);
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
	if (data->map)
		ft_free_array(&data->map);
	if (data->cp_map)
		ft_free_array(&data->cp_map);
	destroy_textures(data);
	mlx_destroy_image(data->mlx_ptr, data->img.img_ptr);
	mlx_destroy_window(data->mlx_ptr, data->mlx_win);
	mlx_destroy_display(data->mlx_ptr);
	free(data->mlx_ptr);
	exit(EXIT_FAILURE);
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
	data->parsing_fd = open(file, O_DIRECTORY);
	if (data->parsing_fd >= 0)
	{
		close(data->parsing_fd);
		clear_data(data, "Program is followed by a directoy not a file\n");
	}
	data->parsing_fd = open(file, O_RDONLY);
	if (data->parsing_fd == -1)
		clear_data(data, "File doen't open\n");
	data->tmp_line = get_next_line(data->parsing_fd);
	while (data->tmp_line && !data->finish_parsing)
	{
		parse_line(data->tmp_line, data);
		if (data->finish_parsing)
			return ;
		free(data->tmp_line);
		data->tmp_line = NULL;
		data->tmp_line = get_next_line(data->parsing_fd);
	}
	if (!data->tmp_line && !data->finish_parsing)
		clear_data(data, "Color or textures are missing\n");
}
