/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltoscani <ltoscani@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/28 12:34:35 by ltoscani          #+#    #+#             */
/*   Updated: 2026/04/28 12:34:40 by ltoscani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	cast_all_rays(t_data *data)
{
	int		x;
	double	camera_x;

	x = 0;
	while (x < NUM_RAYS)
	{
		camera_x = 2 * x / (double)NUM_RAYS - 1;
		setup_ray(data, &data->ray[x], camera_x);
		calculate_step_and_side_dist(data, &data->ray[x]);
		perform_dda(data, &data->ray[x]);
		calculate_wall_height(data, &data->ray[x], x);
		calculate_texture_x(data, &data->ray[x]);
		x++;
	}
}
