/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   win_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 15:45:44 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 15:58:47 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

static void	events_init(t_data *data)
{
	mlx_hook(data->mlx_win, DestroyNotify, SubstructureNotifyMask,
		close_handle, data);
	// Lou's hooks
	mlx_hook(data->mlx_win, KeyPress, KeyPressMask, handle_keypress, data);
	mlx_hook(data->mlx_win, KeyRelease, KeyReleaseMask, handle_keyrelease, data);
	mlx_loop_hook(data->mlx_ptr, update_loop, data);	
}

void	win_init(t_data *data)
{
	data->mlx_ptr = mlx_init();
	if (NULL == data->mlx_ptr)
		clear_data(data, ERR_MALLOC);
	data->mlx_win = mlx_new_window(data->mlx_ptr,
			WIDTH, HEIGHT, NULL);
	if (data->mlx_win == NULL)
	{
		mlx_destroy_display(data->mlx_ptr);
		free (data->mlx_ptr);
		clear_data(data, ERR_MALLOC);
	}
	data->img.img_ptr = mlx_new_image(data->mlx_ptr, WIDTH, HEIGHT);
	if (data->img.img_ptr == NULL)
	{
		mlx_destroy_window(data->mlx_ptr, data->mlx_win);
		mlx_destroy_display(data->mlx_ptr);
		free (data->mlx_ptr);
		clear_data(data, ERR_MALLOC);
	}
	data->img.addr = mlx_get_data_addr(data->img.img_ptr,
			&data->img.bits_per_pixel,
			&data->img.line_length,
			&data->img.endian);
	events_init(data);
}
