/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3D.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tstelken <tstelken@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/10 11:34:27 by tstelken          #+#    #+#             */
/*   Updated: 2026/05/10 17:17:18 by tstelken         ###   ########.fr       */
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
# define WIDTH 900
# define HEIGHT 900
# define TILE_SIZE 64
# define FOV 60
# define NUM_RAYS WIDTH
# define MINIMAP_SCALE 4

# include "libft.h"
# include <fcntl.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "mlx.h"
# include <math.h>
# include <stdlib.h>

typedef enum e_typ_dir
{
	NORD,
	SOUTH,
	WEST,
	EAST,
}	t_typ_dir;

typedef struct s_img
{
	char	*name;
	void	*img_ptr;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_img;

typedef struct s_player
{
	double	x;
	double	y;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	double	move_speed;
	double	rot_speed;
}	t_player;

typedef struct s_ray
{
	double	ray_dir_x;
	double	ray_dir_y;
	int		map_x;
	int		map_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	double	perp_wall_dist;
	int		step_x;
	int		step_y;
	int		hit;
	int		side;
	int		line_height;
	int		draw_start;
	int		draw_end;
	double	wall_x;
	int		tex_x;
}	t_ray;

typedef struct s_texture
{
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
	int		width;
	int		height;
}	t_texture;

typedef struct s_data
{
	char		*name;
	void		*mlx_ptr;
	void		*mlx_win;
	t_img		img;
	char		*tmp_line;
	int			parsing_fd;
	int			color_f;
	int			color_c;
	int			pars_color;
	char		*texture_n;
	char		*texture_w;
	char		*texture_s;
	char		*texture_e;
	int			finish_parsing;
	char		**map;
	char		**cp_map;
	int			map_hight;
	int			p_pos_i;
	int			p_pos_j;
	t_player	player;
	t_ray		ray[NUM_RAYS];
	t_texture	tex_n;
	t_texture	tex_s;
	t_texture	tex_e;
	t_texture	tex_w;
	int			keys[65536];
}	t_data;

typedef struct s_draw
{
	t_texture	tex;
	int			x;
	int			start;
	int			end;
	int			tex_x;
	double		step;
	double		start_pos;
}	t_draw;

/* parsing */
void		clear_data(t_data *data, char *msg);
void		arg_check(int argc, char **argv, t_data *data);
void		check_file(char *file, t_data *data);
void		parse_line(char *line, t_data *data);
void		prep_map_parse(t_data *data, char *line);
int			map_content(t_data *data, char *line);
int			found_p(t_data *data, char *line, int i, int found);
void		is_open(t_data *data, char **map, int i, int j);

/* rendering */
void		win_init(t_data *data);
void		render_background(t_data *data);
void		my_pixel_put(t_img *img, int x, int y, int color);
int			close_handle(t_data *data);
int			update_loop(t_data *data);

/* raycasting */
void		init_player(t_data *data);
void		calculate_delta_dist(t_ray *ray);
void		perform_dda(t_data *data, t_ray *ray);
void		calculate_wall_height(t_data *data, t_ray *ray, int x);
void		cast_all_rays(t_data *data);

/* raycasting helpers (from split files) */
void		setup_ray(t_data *data, t_ray *ray, double camera_x);
void		calculate_step_and_side_dist(t_data *data, t_ray *ray);
void		calculate_texture_x(t_data *data, t_ray *ray);

/* render_walls */
void		render_walls(t_data *data);
void		draw_textured_wall(t_data *data, t_ray *ray, int x);
void		load_textures(t_data *data);
t_texture	get_texture(t_data *data, int side, 
				double ray_dir_x, double ray_dir_y);

/* movement */
int			handle_keypress(int keycode, t_data *data);
int			handle_keyrelease(int keycode, t_data *data);
void		update_player(t_data *data);
void		move_player(t_data *data, double move_x, double move_y);
void		rotate_player(t_data *data, double rot_speed);

#endif
