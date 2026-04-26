/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 15:58:23 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 15:59:34 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	close_handle(t_data *data)
{
	clear_data(data, NULL);
	return (0);
}

// Lou's addings
int	update_loop(t_data *data)
{
	update_player(data);
	render_walls(data);
	return (0);
}
