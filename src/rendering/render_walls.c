/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_walls.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltoscani <ltoscani@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 18:16:22 by ltoscani          #+#    #+#             */
/*   Updated: 2026/04/23 18:16:35 by ltoscani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	load_texture(t_data *data, t_texture *tex, char *path)
{
	tex->img = mlx_xpm_file_to_image(data->mlx_ptr, path, &tex->width, &tex->height);
	if (!tex->img)
		clear_data(data, "Failed to load texture\n");
	tex->addr = mlx_get_data_addr(tex->img, &tex->bpp, &tex->line_len, &tex->endian);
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

void	draw_textured_wall(t_data *data, t_ray *ray, int x)
{
	t_texture	tex;
	double		step;
	double		tex_pos;
	int			y;
	int			tex_y;
	int			color;

	tex = get_texture(data, ray->side, ray->wall_x);
	step = (double)tex.height / ray->line_height;
	tex_pos = (ray->draw_start - HEIGHT / 2 + ray->line_height / 2) * step;
	
	y = ray->draw_start;
	while (y < ray->draw_end)
	{
		tex_y = (int)tex_pos & (tex.height - 1);
		tex_pos += step;
		color = *(int *)(tex.addr + (tex_y * tex.line_len + ray->tex_x * (tex.bpp / 8)));
		my_pixel_put(&data->img, x, y, color);
		y++;
	}
}

void	render_walls(t_data *data)
{
	int	x;

	render_background(data);
	cast_all_rays(data);
	
	x = 0;
	while (x < NUM_RAYS)
	{
		draw_textured_wall(data, &data->ray[x], x);
		x++;
	}
	
	mlx_put_image_to_window(data->mlx_ptr, data->mlx_win, data->img.img_ptr, 0, 0);
}
