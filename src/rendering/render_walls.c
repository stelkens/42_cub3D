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

typedef struct s_draw
{
	t_texture	tex;
	int			x;
	int			start;
	int			end;
	int			tex_x;
	double		step;
	double		start_pos;
}	t_draw;

static void	draw_vertical_stripe(t_data *data, t_draw *d)
{
	int		y;
	int		tex_y;
	int		color;
	double	tex_pos;

	tex_pos = d->start_pos;
	y = d->start;
	while (y < d->end)
	{
		tex_y = (int)tex_pos & (d->tex.height - 1);
		color = *(int *)(d->tex.addr + (tex_y * d->tex.line_len
					+ d->tex_x * (d->tex.bpp / 8)));
		my_pixel_put(&data->img, d->x, y, color);
		tex_pos += d->step;
		y++;
	}
}

void	draw_textured_wall(t_data *data, t_ray *ray, int x)
{
	t_draw	d;

	d.tex = get_texture(data, ray->side, ray->ray_dir_x, ray->ray_dir_y);
	d.step = (double)d.tex.height / ray->line_height;
	d.start_pos = (ray->draw_start - HEIGHT / 2 + ray->line_height / 2)
		* d.step;
	d.x = x;
	d.start = ray->draw_start;
	d.end = ray->draw_end;
	d.tex_x = ray->tex_x;
	draw_vertical_stripe(data, &d);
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
	mlx_put_image_to_window(data->mlx_ptr, data->mlx_win,
		data->img.img_ptr, 0, 0);
}
