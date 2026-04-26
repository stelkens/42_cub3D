/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ltoscani <ltoscani@student.42berlin.d      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 18:15:50 by ltoscani          #+#    #+#             */
/*   Updated: 2026/04/23 18:16:09 by ltoscani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

void	init_player(t_data *data)
{
	// Player position (center of tile)
	data->player.x = data->p_pos_j + 0.5;
	data->player.y = data->p_pos_i + 0.5;
	
	// Direction and plane based on spawn orientation
	if (data->map[data->p_pos_i][data->p_pos_j] == 'N')
	{
		data->player.dir_x = 0;
		data->player.dir_y = -1;
		data->player.plane_x = 0.66;
		data->player.plane_y = 0;
	}
	else if (data->map[data->p_pos_i][data->p_pos_j] == 'S')
	{
		data->player.dir_x = 0;
		data->player.dir_y = 1;
		data->player.plane_x = -0.66;
		data->player.plane_y = 0;
	}
	else if (data->map[data->p_pos_i][data->p_pos_j] == 'E')
	{
		data->player.dir_x = 1;
		data->player.dir_y = 0;
		data->player.plane_x = 0;
		data->player.plane_y = 0.66;
	}
	else if (data->map[data->p_pos_i][data->p_pos_j] == 'W')
	{
		data->player.dir_x = -1;
		data->player.dir_y = 0;
		data->player.plane_x = 0;
		data->player.plane_y = -0.66;
	}
	data->player.move_speed = 0.05;
	data->player.rot_speed = 0.05;
}

void	calculate_delta_dist(t_ray *ray)
{
	if (ray->ray_dir_x == 0)
		ray->delta_dist_x = 1e30;
	else
		ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	
	if (ray->ray_dir_y == 0)
		ray->delta_dist_y = 1e30;
	else
		ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
}

void	perform_dda(t_data *data, t_ray *ray)
{
	ray->hit = 0;
	while (ray->hit == 0)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (data->map[ray->map_y][ray->map_x] == '1')
			ray->hit = 1;
	}
}

void	calculate_wall_height(t_data *data, t_ray *ray, int x)
{
	(void)x; 
	
	if (ray->side == 0)
		ray->perp_wall_dist = (ray->side_dist_x - ray->delta_dist_x);
	else
		ray->perp_wall_dist = (ray->side_dist_y - ray->delta_dist_y);
	
	ray->line_height = (int)(HEIGHT / ray->perp_wall_dist);
	ray->draw_start = -ray->line_height / 2 + HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + HEIGHT / 2;
	if (ray->draw_end >= HEIGHT)
		ray->draw_end = HEIGHT - 1;
	
	// Calculate texture X coordinate
	if (ray->side == 0)
		ray->wall_x = data->player.y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		ray->wall_x = data->player.x + ray->perp_wall_dist * ray->ray_dir_x;
	ray->wall_x -= floor(ray->wall_x);
	ray->tex_x = (int)(ray->wall_x * (double)TILE_SIZE);
	if ((ray->side == 0 && ray->ray_dir_x > 0) || 
	    (ray->side == 1 && ray->ray_dir_y < 0))
		ray->tex_x = TILE_SIZE - ray->tex_x - 1;
}

void	cast_all_rays(t_data *data)
{
	int		x;
	double	camera_x;

	x = 0;
	while (x < NUM_RAYS)
	{
		camera_x = 2 * x / (double)NUM_RAYS - 1;
		data->ray[x].ray_dir_x = data->player.dir_x + data->player.plane_x * camera_x;
		data->ray[x].ray_dir_y = data->player.dir_y + data->player.plane_y * camera_x;
		
		data->ray[x].map_x = (int)data->player.x;
		data->ray[x].map_y = (int)data->player.y;
		
		calculate_delta_dist(&data->ray[x]);
		
		// Calculate step and initial side distance
		if (data->ray[x].ray_dir_x < 0)
		{
			data->ray[x].step_x = -1;
			data->ray[x].side_dist_x = (data->player.x - data->ray[x].map_x) * data->ray[x].delta_dist_x;
		}
		else
		{
			data->ray[x].step_x = 1;
			data->ray[x].side_dist_x = (data->ray[x].map_x + 1.0 - data->player.x) * data->ray[x].delta_dist_x;
		}
		
		if (data->ray[x].ray_dir_y < 0)
		{
			data->ray[x].step_y = -1;
			data->ray[x].side_dist_y = (data->player.y - data->ray[x].map_y) * data->ray[x].delta_dist_y;
		}
		else
		{
			data->ray[x].step_y = 1;
			data->ray[x].side_dist_y = (data->ray[x].map_y + 1.0 - data->player.y) * data->ray[x].delta_dist_y;
		}
		
		perform_dda(data, &data->ray[x]);
		calculate_wall_height(data, &data->ray[x], x);
		x++;
	}
}
