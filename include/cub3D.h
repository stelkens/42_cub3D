/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 11:34:27 by tstelken          #+#    #+#             */
/*   Updated: 2026/04/23 14:28:25 by tstelken         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define O_DIRECTORY 020000000
# define ERR_WRONG_TYP "Wrong type identifier\n"
# define ERR_DOUBLE_IN "Type identifier should be only one time in file\n"
# define ERR_COLOR_R "Color RGB must be in range [0-225]\n"
# define ERR_MALLOC "Allocation Fail\n"
# define ERR_MAP_LEAK "Map is not surrounded by walls or has a hole\n"


# include "libft.h"
# include "stdio.h" //test
# include <fcntl.h>

// typedef enum e_map_parse
// {
// 	BEFORE,
// 	IN,
// }	t_map_parse;

typedef enum e_typ_dir
{
	NORD,
	SOUTH,
	WEST,
	EAST,
}	t_typ_dir;

typedef struct s_data
{
	char			*tmp_line;
	int				parsing_fd;
	int				color_f;
	int				color_c;
	char			*texture_n;
	char			*texture_w;
	char			*texture_s;
	char			*texture_e;
	int				finish_parsing;
	char			**map;
	char			**cp_map;
	int				map_hight;
	int				p_pos_i;
	int				p_pos_j;
}					t_data;

/*______________PROTOTYPES______________*/

/*check_input.c*/
void	clear_data(t_data *data, char *msg);
void	arg_check(int argc, char **argv, t_data *data);
void	check_file(char *file, t_data *data);

/*parse_file.c*/
void	parse_line(char *line, t_data *data);

/*parse_map.c*/
void	prep_map_parse(t_data *data, char *line);
//void	parse_map(t_data *data, char *line);

/*helper.c*/
int		map_content(t_data *data, char *line);
int		found_p(t_data *data, char *line, int i, int found);
void	is_open(t_data *data, char **map, int i, int j);

#endif
