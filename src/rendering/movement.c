/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltoscani <ltoscani@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 18:16:49 by ltoscani          #+#    #+#             */
/*   Updated: 2026/04/23 18:17:02 by ltoscani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	handle_keypress(int keycode, t_data *data)
{
	if (keycode == XK_Escape)
		clear_data(data, NULL);
	if (keycode >= 0 && keycode < 65536)  // Check bounds
		data->keys[keycode] = 1;
	return (0);
}

int	handle_keyrelease(int keycode, t_data *data)
{
	if (keycode >= 0 && keycode < 65536)  // Check bounds
		data->keys[keycode] = 0;
	return (0);
}

void	move_player(t_data *data, double move_x, double move_y)
{
	double	new_x;
	double	new_y;
	int		map_x;
	int		map_y;

	new_x = data->player.x + move_x;
	new_y = data->player.y + move_y;
	map_x = (int)new_x;
	map_y = (int)new_y;
	
	// Check collision with walls
	if (data->map[map_y][(int)data->player.x] != '1')
		data->player.y = new_y;
	if (data->map[(int)data->player.y][map_x] != '1')
		data->player.x = new_x;
}

void	rotate_player(t_data *data, double rot_speed)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = data->player.dir_x;
	data->player.dir_x = data->player.dir_x * cos(rot_speed) - data->player.dir_y * sin(rot_speed);
	data->player.dir_y = old_dir_x * sin(rot_speed) + data->player.dir_y * cos(rot_speed);
	
	old_plane_x = data->player.plane_x;
	data->player.plane_x = data->player.plane_x * cos(rot_speed) - data->player.plane_y * sin(rot_speed);
	data->player.plane_y = old_plane_x * sin(rot_speed) + data->player.plane_y * cos(rot_speed);
}

void	update_player(t_data *data)
{
	double	move_speed;
	double	rot_speed;

	move_speed = data->player.move_speed;
	rot_speed = data->player.rot_speed;
	
	if (data->keys[XK_w] || data->keys[XK_Up])
	{
		move_player(data, data->player.dir_x * move_speed, 
				   data->player.dir_y * move_speed);
	}
	if (data->keys[XK_s] || data->keys[XK_Down])
	{
		move_player(data, -data->player.dir_x * move_speed, 
				   -data->player.dir_y * move_speed);
	}
	if (data->keys[XK_a])
	{
		move_player(data, -data->player.plane_x * move_speed, 
				   -data->player.plane_y * move_speed);
	}
	if (data->keys[XK_d])
	{
		move_player(data, data->player.plane_x * move_speed, 
				   data->player.plane_y * move_speed);
	}
	if (data->keys[XK_Left])
		rotate_player(data, -rot_speed);
	if (data->keys[XK_Right])
		rotate_player(data, rot_speed);
}
