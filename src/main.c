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

	ft_bzero(&data, sizeof(data));
	win_init(&data);
	arg_check(argc, argv, &data);
	check_file(argv[1], &data);
	render_background(&data);
	mlx_loop(data.mlx_ptr);
	if (!data.finish_parsing)
		return (1);
	//print content for testing
	ft_printf("dachfarbe = %d / %X in hex\nbodenfarbe = %d / %X in hex\n",
		data.color_c, (unsigned int)data.color_c, data.color_f, (unsigned int)data.color_f);
	if (data.texture_n)
		ft_printf("noth path: %s\n", data.texture_n);
	if (data.texture_e)
		ft_printf("east path: %s\n", data.texture_e);
	if (data.texture_s)
		ft_printf("south path: %s\n", data.texture_s);
	if (data.texture_n)
		ft_printf("west path: %s\n", data.texture_w);
	int i = 0;
	while (data.map[i])
	{
		printf("%s\n",data.map[i++]);
	}
	printf("Player position: x %d| y %d = %c\n", data.p_pos_j, data.p_pos_i, data.map[data.p_pos_i][data.p_pos_j]);
	clear_data(&data, NULL);
	return (0);
}
