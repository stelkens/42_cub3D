/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 11:34:33 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 16:23:20 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"

int	main(int argc, char **argv)
{
	t_data	data;

	// Lou's edit : UPDATED MAIN
	ft_bzero(&data, sizeof(data));
	win_init(&data);
	arg_check(argc, argv, &data);
	check_file(argv[1], &data);
	init_player(&data);
	load_textures(&data);
	render_walls(&data);
	mlx_loop(data.mlx_ptr);
	return (0);
}
