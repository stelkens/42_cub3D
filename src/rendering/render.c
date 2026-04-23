/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 16:23:44 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 16:31:37 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

/*dst is the adress from the bytes, where the color
of the pixle is safed */
void	my_pixel_put(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_length) + (x * (img->bits_per_pixel / 8));
	*(unsigned int *)dst = color; 
}

void	render_background(t_data *data)
{
	int	x;
	int	y;

	y = -1;
	while (++y < (HEIGHT / 2))
	{
		x = -1;
		while (++x < WIDTH)
		{
			my_pixel_put(&data->img, x, y, data->color_c);
		}
	}
	while (y < (HEIGHT))
	{
		x = -1;
		while (++x < WIDTH)
		{
			my_pixel_put(&data->img, x, y, data->color_f);
		}
		++y;
	}
	mlx_put_image_to_window(data->mlx_ptr, data->mlx_win,
		data->img.img_ptr, 0, 0);
}
