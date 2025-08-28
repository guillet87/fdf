/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fdf.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fguillet <fguillet@student.42perpignan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/07/01 14:34:21 by fguillet          #+#    #+#             */
/*   Updated: 2023/10/24 22:49:59 by fguillet         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# include "./minilibx-linux/mlx.h"
# include "./gnl/get_next_line.h"
# include "./libft/libft.h"

# include <stdlib.h>
# include <stdio.h>
# include <math.h>

# define W_WIDTH 1920
# define W_HEIGHT 2075

typedef struct s_color
{
	unsigned char	red;
	unsigned char	green;
	unsigned char	blue;
}	t_color;

typedef struct s_fdf
{
	int			width;
	int			height;
	int			**z_matrix;
	t_color		**pre_color;
	double		zoom;
	int			color;
	int			shift_x;
	int			shift_y;
	int			top;
	double		projection_x;
	double		projection_y;
	double		scale;

	void		*mlx_ptr;
	void		*mlx_win;
	void		*img;
	char		*addr;
	int			bpp;
	int			line_length;
	int			endian;
}	t_fdf;

typedef struct s_point
{
	double	x;
	double	y;
	double	z;
	t_color	point_color;
}	t_point;

int		close_window(t_fdf *data);
int		deal_key(int key, t_fdf *data);
void	my_mlx_pixel_put(t_fdf *data, int x, int y, int color);
void	ft_drawing(t_fdf *data);
int		ft_color(t_color start, t_color end, double ratio);
t_color	ft_color_positive(double ratio);
t_color	ft_color_negative(double ratio);
t_color	ft_pre_color_2(double ratio);
void	ft_pre_color(t_fdf *data, t_point *start, t_point *end);
void	sub_bresenham(t_point *sta, t_point *end, t_fdf *data);
void	bresenham(t_point start, t_point end, t_fdf *data);
void	draw_horizontal(t_fdf *data);
void	draw_vertical(t_fdf *data);
void	draw(t_fdf *data);
void	ft_error_0(t_fdf *data);
void	ft_error_1(t_fdf *data, char *line, int fd);
void	ft_error_2(t_fdf *data, char *line, int fd);
void	ft_error_3(t_fdf *data, char *line, char **tab, int fd);
int		get_height(char *file_name, t_fdf *data);
int		get_width_2(char *line);
int		get_width(char *file_name, t_fdf *data);
void	fill_matrix(t_fdf *data, int fd);
void	read_file(char *file_name, t_fdf *data);
void	ft_init_2(t_fdf *data);
int		checker(char *line, int i);
void	ft_init(int *w, int *i);
int		ft_caca(char **tab, char *line, int i);
char	*ft_strcpy_modified(char *str);
void	free_tab(char **tab);
int		is_in_the_base(char c, char *base_1, char *base_2);
void	ft_atoi_base_modified(char	*tab, t_color *color);
int		ft_get_height_and_color(char *str, t_color *color);
int		ft_check_width(char *line, int width);
int		round_number(double num);
double	ft_max(double *x_step, double *y_step);
void	isometric(t_fdf *data);
void	dimetric(t_fdf *data);

#endif