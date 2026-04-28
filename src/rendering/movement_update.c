/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement_update.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltoscani <ltoscani@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 12:37:35 by ltoscani          #+#    #+#             */
/*   Updated: 2026/04/28 12:37:37 by ltoscani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

static void	move_forward_back(t_data *data, double speed)
{
	if (data->keys[XK_w] || data->keys[XK_Up])
	{
		move_player(data, data->player.dir_x * speed,
			data->player.dir_y * speed);
	}
	if (data->keys[XK_s] || data->keys[XK_Down])
	{
		move_player(data, -data->player.dir_x * speed,
			-data->player.dir_y * speed);
	}
}

static void	move_strafe(t_data *data, double speed)
{
	if (data->keys[XK_a])
	{
		move_player(data, -data->player.plane_x * speed,
			-data->player.plane_y * speed);
	}
	if (data->keys[XK_d])
	{
		move_player(data, data->player.plane_x * speed,
			data->player.plane_y * speed);
	}
}

static void	rotate_left_right(t_data *data, double rot_speed)
{
	if (data->keys[XK_Left])
		rotate_player(data, -rot_speed);
	if (data->keys[XK_Right])
		rotate_player(data, rot_speed);
}

void	update_player(t_data *data)
{
	double	move_speed;
	double	rot_speed;

	move_speed = data->player.move_speed;
	rot_speed = data->player.rot_speed;
	move_forward_back(data, move_speed);
	move_strafe(data, move_speed);
	rotate_left_right(data, rot_speed);
}
