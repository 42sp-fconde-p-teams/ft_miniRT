/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   miniRT.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thfernan <thfernan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/25 20:43:25 by fconde-p          #+#    #+#             */
/*   Updated: 2026/11/28 12:54:56 by thfernan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

/* ============================ INCLUDES ============================ */
# include "../lib/libft/libft.h"
# include "../lib/minilibx/mlx.h"
# include <unistd.h>
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>
# include <math.h>

/* ============================ DEFINES ============================= */
/* Window */
# define WIN_WIDTH		800
# define WIN_HEIGHT		600
# define MOVE_SPEED		0.5
# define ROT_SPEED		0.05

/* Keyboard (X11 keysym) */
# define KEY_ESC		65307
# define KEY_W			119
# define KEY_A			97
# define KEY_S			115
# define KEY_D			100
# define KEY_UP			65362
# define KEY_DOWN		65364
# define KEY_LEFT		65361
# define KEY_RIGHT		65363

/* Math / validation */
# define FOV_MIN		0
# define FOV_MAX		180
# define EPSILON		1e-9

/* ============================= ENUMS ============================== */
typedef enum e_type
{
	TYPE_SPHERE,
	TYPE_PLANE,
	TYPE_CYLINDER
}	t_type;

/* ============================ STRUCTS ============================= */
/* --- Math --- */
typedef struct s_vec3
{
	double	x;
	double	y;
	double	z;
}	t_vec3;

typedef struct s_rgb
{
	int	red;
	int	green;
	int	blue;
}	t_rgb;

typedef struct s_ray
{
	t_vec3	origin;
	t_vec3	direction;
}	t_ray;

typedef struct s_quadratic
{
	double	a;
	double	b;
	double	c;
	double	discriminant;
}	t_quadratic;

/* --- Scene objects --- */
typedef struct s_sphere
{
	t_vec3			center;
	double			diameter;
	t_rgb			color;
	struct s_sphere	*next;
}	t_sphere;

typedef struct s_plain
{
	t_vec3			coord_point;
	t_vec3			vector;
	t_rgb			color;
	struct s_plain	*next;
}	t_plain;

typedef struct s_cylinder
{
	t_vec3				coord_center;
	t_vec3				vector;
	double				diameter;
	double				height;
	t_rgb				color;
	struct s_cylinder	*next;
}	t_cylinder;

/* --- Scene / camera / light --- */
typedef struct s_ambience
{
	double	lighting;
	t_rgb	color;
	int		is_set;
}	t_ambience;

typedef struct s_camera
{
	t_vec3	origin;
	t_vec3	direction;
	int		fov;
	int		is_set;
}	t_camera;

typedef struct s_camera_basis
{
	t_vec3	right;
	t_vec3	up;
	t_vec3	forward;
}	t_camera_basis;

typedef struct s_light
{
	t_vec3	coord_pol;
	double	lighting;
	int		is_set;
}	t_light;

typedef struct s_scene
{
	t_ambience	ambience;
	t_camera	camera;
	t_light		light;
	t_sphere	*sphere;
	t_plain		*plain;
	t_cylinder	*cylinder;
}	t_scene;

/* --- Rendering / MLX --- */
typedef struct s_hit
{
	t_type	type;
	void	*object;
	double	t;
	t_vec3	normal;
	t_vec3	point;
}	t_hit;

typedef struct s_img
{
	void	*img_ptr;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_img;

typedef struct s_mlx_wrap
{
	void	*mlx;
	void	*mlx_win;
	t_img	img;
	t_scene	*scene;

}	t_mlx_wrap;

/* ========================== PROTOTYPES ============================ */
/* --- Vector math --- */
t_vec3	vec3(double x, double y, double z);
t_vec3	vec3_add(t_vec3 a, t_vec3 b);
t_vec3	vec3_sub(t_vec3 a, t_vec3 b);
t_vec3	vec3_mul(t_vec3 v, double t);
t_vec3	vec3_cross(t_vec3 a, t_vec3 b);
t_vec3	vec3_normalize(t_vec3 v);
double	vec3_length(t_vec3 v);
double	vec3_dot(t_vec3 a, t_vec3 b);
int		vec3_almost_equal(t_vec3 a, t_vec3 b);

/* --- Ray / intersection --- */
t_ray	ray(t_vec3 origin, t_vec3 direction);
t_vec3	pick_world_up(t_vec3 forward);
void	compute_camera_basis(t_camera cam, t_camera_basis *basis);
int		intersect_sphere(t_ray ray, t_sphere sphere, double *distance);
int		intersect_plane(t_ray ray, t_plain plane, double *distance);
int		intersect_cylinder(t_ray ray, t_cylinder cyl, double *distance);
t_hit	trace_scene(t_ray ray, t_scene *scene);
t_vec3	generate_ray_direction(t_camera cam, int x, int y);
void	check_spheres(t_ray ray, t_sphere *list, t_hit *hit);
void	check_planes(t_ray ray, t_plain *list, t_hit *hit);
void	check_cylinders(t_ray ray, t_cylinder *list, t_hit *hit);

/* --- Shading / lighting --- */
t_rgb	trace_pixel(t_mlx_wrap *wrap, int x, int y);
t_rgb	shade_hit(t_mlx_wrap *wrap, t_hit *hit);
t_rgb	get_object_color(t_hit *hit);
t_rgb	compute_ambient(t_mlx_wrap *wrap, t_rgb color);
t_rgb	compute_diffuse(t_mlx_wrap *wrap, t_rgb color,
			t_vec3 hit_point, t_vec3 normal);
t_rgb	compute_specular(t_mlx_wrap *wrap,
			t_vec3 hit_point, t_vec3 normal, t_vec3 light_dir);
t_rgb	compute_lighting(t_mlx_wrap *wrap, t_rgb color,
			t_vec3 hit_point, t_vec3 normal);
t_rgb	add_lights(t_rgb ambient, t_rgb diffuse, t_rgb specular);
int		is_in_shadow(t_scene *scene, t_vec3 hit_point,
			t_vec3 light_dir, double distance_to_light);
int		limit_rgb(int value);

/* --- Rendering / window --- */
void	render(t_mlx_wrap *wrap);
void	ft_put_pixel(t_img *img, int x, int y, t_rgb color);
int		init_window(t_scene *scene, t_mlx_wrap *mlx_wrap);
void	move_camera(t_camera *cam, double speed);
void	strafe_camera(t_camera *cam, double speed);
void	rotate_yaw(t_camera *cam, double angle);
void	rotate_pitch(t_camera *cam, double angle);
int		close_window(t_mlx_wrap *mlx_wrap);
int		close_btn(void *param);
void	cleanup(t_mlx_wrap *wrap);

/* --- Parsing / validation --- */
int		check_extension(char *file_name);
int		read_file(char *file, t_scene *scene);
int		check_line(char **split_line, t_scene *scene);
int		check_ambience(char **line, t_scene *scene);
int		check_camera(char **line, t_scene *scene);
int		check_light(char **line, t_scene *scene);
int		check_sphere(char **line);
int		check_plain(char **line);
int		check_cylinder(char **line);
int		check_coordinates(char *coord);
int		check_coordinates_in_range(double min, double max, char *coord);
int		check_rgb_val(char *rgb);
int		check_double_in_range(double min, double max, double num);

/* --- Scene setters / cleanup --- */
int		set_ambience(char **split_line, t_scene *scene);
int		set_camera(char **split_line, t_scene *scene);
int		set_light(char **split_line, t_scene *scene);
int		set_sphere(char **split_line, t_scene *scene);
int		set_plain(char **split_line, t_scene *scene);
int		set_cylinder(char **split_line, t_scene *scene);
int		free_scene(t_scene *scene);

/* --- Utils --- */
double	ft_atod(char *nptr);
size_t	ft_count_split_elements(char **splited);
int		ft_free_double_ptr(char **s, size_t j);
int		ft_double_equals(double d_a, double d_b);
int		ft_double_greater_than(double d_a, double d_b);
int		ft_double_less_than(double d_a, double d_b);
int		ft_is_double(char *str);
int		ft_is_int(char *str);

#endif