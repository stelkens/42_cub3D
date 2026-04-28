/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_init.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltoscani <ltoscani@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 12:32:10 by ltoscani          #+#    #+#             */
/*   Updated: 2026/04/28 12:32:25 by ltoscani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

static void	set_player_n(t_data *data)
{
	data->player.dir_x = 0;
	data->player.dir_y = -1;
	data->player.plane_x = 0.66;
	data->player.plane_y = 0;
}

static void	set_player_s(t_data *data)
{
	data->player.dir_x = 0;
	data->player.dir_y = 1;
	data->player.plane_x = -0.66;
	data->player.plane_y = 0;
}

static void	set_player_e(t_data *data)
{
	data->player.dir_x = 1;
	data->player.dir_y = 0;
	data->player.plane_x = 0;
	data->player.plane_y = 0.66;
}

static void	set_player_w(t_data *data)
{
	data->player.dir_x = -1;
	data->player.dir_y = 0;
	data->player.plane_x = 0;
	data->player.plane_y = -0.66;
}

void	init_player(t_data *data)
{
	char	orientation;

	data->player.x = data->p_pos_j + 0.5;
	data->player.y = data->p_pos_i + 0.5;
	orientation = data->map[data->p_pos_i][data->p_pos_j];
	if (orientation == 'N')
		set_player_n(data);
	else if (orientation == 'S')
		set_player_s(data);
	else if (orientation == 'E')
		set_player_e(data);
	else if (orientation == 'W')
		set_player_w(data);
	data->player.move_speed = 0.05;
	data->player.rot_speed = 0.05;
}
