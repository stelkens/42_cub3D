/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_texture.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltoscani <ltoscani@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 12:39:08 by ltoscani          #+#    #+#             */
/*   Updated: 2026/04/28 12:39:15 by ltoscani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	load_texture(t_data *data, t_texture *tex, char *path)
{
	tex->img = mlx_xpm_file_to_image(data->mlx_ptr, path,
			&tex->width, &tex->height);
	if (!tex->img)
		clear_data(data, "Failed to load texture\n");
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp,
			&tex->line_len, &tex->endian);
}

void	load_textures(t_data *data)
{
	load_texture(data, &data->tex_n, data->texture_n);
	load_texture(data, &data->tex_s, data->texture_s);
	load_texture(data, &data->tex_e, data->texture_e);
	load_texture(data, &data->tex_w, data->texture_w);
}

t_texture	get_texture(t_data *data, int side, double wall_x)
{
	(void)wall_x;
	if (side == 0)
	{
		if (data->ray->ray_dir_x > 0)
			return (data->tex_e);
		else
			return (data->tex_w);
	}
	else
	{
		if (data->ray->ray_dir_y > 0)
			return (data->tex_s);
		else
			return (data->tex_n);
	}
}
