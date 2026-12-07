/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: elel-yak <elel-yak@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/12/08 04:36:01 by elel-yak          #+#    #+#             */
/*   Updated: 2023/12/27 13:33:53 by elel-yak         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAIN_H
# define MAIN_H
# include <mlx.h>
# include <stdio.h>
# include <stdlib.h>
# include <math.h>
# include <limits.h>
# include <pthread.h>
# include <time.h>
# include "libft/libft.h"
# define MAXFLOAT 3.40282346638528859811704183484516925e+38F
# define M_PI 3.14159265358979323846
# define WIDTH 800
# define HEIGHT 600
# define EPSILON 0.0001f
# define MAX_BOUNCES 5
# define MAX_MIP 14
# define LAUNCH_MAX 23
# define LAUNCH_MODES 4
# define LAUNCH_OPTS 4
# define AUDIO_RATE 22050
# define AUDIO_CHUNK 512
# define AUDIO_REST -100
# define AUDIO_SETPIPE_SZ 1031
# define BACKWARD 0
# define FORWARD 1

enum
{
	SPHERE = 1,
	PLANE = 2,
	CYLINDER = 3,
	CONE = 4,
	TRIANGLE = 5,
	HALF_SPHERE = 6,
	DISK = 7,
	PARABOLOID = 8,
	TORUS = 9,
	NEG_SPHERE = 10,
};

enum
{
	PAT_NONE = 0,
	PAT_CHECKER = 1,
	PAT_STRIPE = 2,
	PAT_MARBLE = 3,
	PAT_PPM = 4,
};

typedef struct s_ppm
{
	int				w;
	int				h;
	unsigned char	*rgb;
	int				nlev;
	int				lod;
	int				lw[MAX_MIP];
	int				lh[MAX_MIP];
	unsigned char	*lev[MAX_MIP];
	size_t			goff[MAX_MIP];
}	t_ppm;

typedef struct s_vector
{
	float	x;
	float	y;
	float	z;
}	t_vector;

typedef struct s_matrix
{
	int		rows;
	int		cols;
	float	**matrix;
}	t_matrix;

typedef struct s_ray
{
	t_vector	point1;
	t_vector	point2;
	t_vector	direction;
}	t_ray;

typedef struct s_camera
{
	t_vector	origin;
	t_vector	lookat;
	t_vector	up_vector;
	t_vector	cam_u;
	t_vector	cam_w;
	t_vector	cam_v;
	t_vector	screen_center;
	t_vector	screen_u;
	t_vector	screen_v;
	float		fov;
	float		aspect_ratio;
	float		focal_length;
	float		horizontal;
}	t_camera;

typedef struct s_data
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_data;

typedef struct s_launch
{
	void	*mlx;
	void	*win;
	t_data	img;
	char	*scenes[LAUNCH_MAX];
	int		nscene;
	int		mode;
	int		scene;
	int		col;
	int		opt[LAUNCH_OPTS];
	int		orow;
	char	*msg;
}	t_launch;

typedef struct s_image
{
	float	**red;
	float	**green;
	float	**blue;
}	t_image;

typedef struct s_info
{
	struct s_object	*e;
	t_vector		hitpoint;
	t_vector		normal;
}	t_info;

typedef struct s_object
{
	int			type;
	t_vector	translation;
	t_vector	rotation;
	t_vector	scale;
	t_vector	d_normal;
	t_vector	base_color;
	float		radius;
	float		height;
	int			has_material;
	float		reflectivity;
	float		shininess;
	float		mirror;
	float		transp;
	float		ior;
	int			pattern;
	float		bump;
	float		orbit;
	float		incl;
	float		drift;
	float		ecc;
	float		node;
	float		peri;
	float		phase;
	float		axis;
	t_vector	home;
	t_ppm		*tex;
	int			is_neg;
	int			emit;
	int			no_cast;
	t_matrix	**gtfm;
	int			(*hit)(t_ray *ray, struct s_info *info);
}	t_object;

typedef struct s_light
{
	t_vector	position;
	t_vector	color;
	float		intensity;
	int			is_dir;
	float		radius;
}	t_light;

typedef struct s_ambiant
{
	float		ratio;
	t_vector	color;
}	t_ambiant;

typedef struct s_hud
{
	int					show;
	double				fps;
	double				ms;
	double				last_poll;
	unsigned long long	cpu_tot;
	unsigned long long	cpu_idl;
	int					cpu_pct;
	int					gpu_pct;
	int					temp_c;
	void				*bar;
}	t_hud;

typedef struct s_vars
{
	void			*mlx;
	void			*win;
	t_data			*mlx_img;
	t_camera		camera;
	t_image			*image;
	t_object		*objects;
	t_light			*lights;
	t_ambiant		*ambient;
	t_vector		*buffer_img;
	int				frames;
	unsigned int	rng_state;
	int				pos;
	int				len;
	int				pos1;
	int				len1;
	int				max_frames;
	int				stereo_mode;
	int				use_gpu;
	int				gpu_ok;
	void			*gpu;
	int				animate;
	int				tick;
	int				filter_mode;
	int				anim_paused;
	int				anim_step;
	int				drag_mode;
	int				drag_x;
	int				drag_y;
	t_object		*sel_obj;
	t_hud			hud;
	int				audio_pid;
	int				audio_ctl;
	int				audio_on;
}	t_vars;

typedef struct s_song
{
	float	base;
	float	duty;
	int		step_len;
	int		drum;
	int		lead[16];
	int		bass[16];
	int		trans[4];
}	t_song;

typedef struct s_synth
{
	t_song			song;
	unsigned int	pos;
	unsigned int	lfsr;
	int				cur;
	int				mute;
	int				fd;
	int				pid;
	float			lf;
	float			bf;
	float			lph;
	float			bph;
}	t_synth;

typedef struct s_norm
{
	t_ray		back_ray;
	t_vector	ray_dir;
	t_vector	localpoi;
	float		t1;
	float		t2;
	float		b;
	float		c;
	float		delta;
}	t_norm;

typedef struct s_norm1
{
	int			x;
	int			y;
	float		xfact;
	float		yfact;
	t_ray		ray;
	t_vector	color;
	float		normx;
	float		normy;
	int			intfound;
	t_info		info;
	float		xoff;
	float		yoff;
}	t_norm1;

typedef struct s_norm2
{
	int		i;
	float	dist;
	float	mindist;
	int		validint;
	int		intfound;
	t_info	test;
}	t_norm2;

typedef struct s_norm3
{
	int		validint;
	int		i;
	t_info	test;
	float	dist;
}	t_norm3;

typedef struct s_norm4
{
	int			illumination;
	int			i;
	t_ray		light_ray;
	t_vector	lighdir;
	float		lighdist;
	int			validint;
}	t_norm4;

typedef struct s_norm5
{
	t_vector	diff_color;
	float		intensity;
	float		red;
	float		green;
	float		blue;
	int			i;
	int			valid_ilum;
}	t_norm5;

typedef struct s_norm6
{
	t_vector	spc_color;
	t_vector	lighdir;
	t_vector	r;
	t_vector	v;
	t_vector	start;
	t_ray		light_ray;
	float		intensity;
	float		prod;
	int			i;
	int			validint;
	float		red;
	float		green;
	float		blue;
}	t_norm6;

typedef struct s_thr_arg
{
	t_vars			*vars;
	int				y0;
	int				y1;
	unsigned int	rng;
	float			xfact;
	float			yfact;
}	t_thr_arg;

unsigned int	rand_pcg(unsigned int *rng_state);
float			random_float(unsigned int *rng_state, float min, float max);
void			initialize_raytrace(t_vars *vars, t_norm1 *norm);
void			process_pixel(t_vars *vars, t_norm1 *norm, unsigned int *rng);
void			raytrace_rows(t_thr_arg *arg);
int				rt_thread_count(void);
void			threaded_raytrace(t_vars *vars);
void			threaded_rows(t_vars *vars, int y0, int y1);
void			raytrace(t_vars *vars);
void			cleanup_vars(t_vars *vars);
int				close_hook(t_vars *vars);
int				print_rt_help(void);
void			my_mlx_put_pixel(t_data *img, int x, int y, unsigned int color);
int				run_launcher(void);
int				launcher_scan(t_launch *l);
void			launcher_free(t_launch *l);
int				launcher_draw(t_launch *l);
int				launcher_key(int key, t_launch *l);
int				launcher_click(int btn, int x, int y, t_launch *l);
int				launcher_quit(t_launch *l);
void			launcher_start(t_launch *l);
char			*mode_name(int i);
char			*mode_hint(int i);
void			opt_cycle(t_launch *l, int row, int step);
void			audio_start(t_vars *vars, const char *scene);
void			audio_toggle(t_vars *vars);
void			audio_stop(t_vars *vars);
void			synth_init(t_synth *s, const char *scene);
void			synth_render(t_synth *s, unsigned char *buf, int n);
void			pick_song(t_song *s, const char *scene);
void			song_pop(t_song *s);
void			song_techno(t_song *s);
void			apply_launch_env(t_launch *l);
void			draw_options(t_launch *l);
int				gpu_init(t_vars *vars);
void			gpu_shutdown(t_vars *vars);
int				gpu_raytrace(t_vars *vars);
void			gpu_reset_camera(t_vars *vars);
void			gpu_sync_motion(t_vars *vars);
void			reset_accum(t_vars *vars);
void			capture_rest_pose(t_vars *vars);
void			apply_scene_motion(t_vars *vars);
void			plane_xy(t_object *o, int tick, float *x, float *y);
void			rot_peri(t_object *o, float *x, float *y);
void			tilt_node(t_object *o, float x1, float y1, t_vector *p);
void			rebuild_camera(t_camera *cam);
int				handle_keypress(int keycode, t_vars *vars);
void			handle_anim_key(int keycode, t_vars *vars);
int				mouse_press(int btn, int x, int y, t_vars *vars);
int				mouse_release(int btn, int x, int y, t_vars *vars);
int				mouse_move(int x, int y, t_vars *vars);
void			pick_shape(t_vars *vars, int x, int y);
void			drag_shape(t_vars *vars, int x, int y);
t_vector		apply_filter(int mode, t_vector c);
void			cycle_filter(t_vars *vars);
void			export_ppm(t_vars *vars, const char *path);
void			object_uv(t_info *info, float *u, float *v);
t_vector		sample_surface_color(t_info *info);
void			apply_bump(t_info *info);
t_ppm			*load_ppm(const char *path);
void			free_ppm(t_ppm *ppm);
t_vector		sample_ppm(t_ppm *ppm, float u, float v);
void			build_mips(t_ppm *p);
void			update_tex_lod(t_vars *vars);
t_matrix		*create_matrix(int rows, int cols);
int				loop(t_vars *vars);
int				test_intersection(t_ray *ray, t_object *objects, t_info *info);
//Vector
float			square(float a);
void			print_vec(t_vector a);
t_vector		new_vec(float x, float y, float z);
t_vector		sub_vec(t_vector a, t_vector b);
t_vector		add_vec(t_vector a, t_vector b);
t_vector		scale_vec(t_vector a, float t);
float			length2(t_vector a);
float			length(t_vector a);
t_vector		normalized(t_vector a);
float			dot_product(t_vector a, t_vector b);
t_vector		cross_product(t_vector a, t_vector b);
t_vector		reflect(t_vector d, t_vector normal);
t_vector		get_rotation_vector(t_vector normal);
//Matrix
void			fill_mt(t_matrix *mt, float *values);
float			*create_cols(int c);
t_matrix		*create_matrix(int rows, int cols);
float			determinant(t_matrix *mt);
float			cofactor(t_matrix *mt, int row, int column);
t_matrix		*inverse(t_matrix *mt);
void			set_to_indentity(t_matrix *mt);
void			print_matrix(t_matrix *matrix);
void			delete_matrix(t_matrix *_this);
void			copy_clmn(float *clm1, float *clm2, int column, int size);
t_matrix		*submatrix(t_matrix *mt, int row, int column);
float			minor(t_matrix *mt, int row, int column);
t_matrix		*mt_multiplication(t_matrix *mt1, t_matrix *mt2);
t_matrix		*safe_matrix_multy(t_matrix *mt1, t_matrix *mt2);

t_matrix		**set_transform(t_vector t, t_vector r, t_vector s);
t_ray			apply_transform(t_ray *ray, t_matrix **gtfm, int dirflag);
t_vector		apply_transform_vector(t_vector *input, t_matrix **gtfm,
					int dirflag);

// Transformation
t_matrix		*rotation_matrix_y(float angle);
t_matrix		*rotation_matrix_z(float angle);
t_matrix		*translation_matrix(t_vector *v);
t_matrix		*scaling_matrix(t_vector *v);
t_matrix		*rotation_matrix_x(float angle);

// camera setup
void			intialize_camera(t_camera *camera);
t_ray			generate_ray(float x, float y, t_camera *camera);
t_ray			new_ray(t_vector point1, t_vector point2);

// image setup
t_image			*new_image(void);
void			delete_image(t_image *image);
void			set_pixel(t_image *image, int x, int y, t_vector color);
t_data			*new_mlx_img(t_vars *vars);
void			blit_frame(t_vars *vars);
int				expose_hook(t_vars *vars);
double			hud_now_sec(void);
void			hud_poll_sys(t_hud *h);
void			hud_update(t_vars *vars, double dt_ms);
void			hud_draw(t_vars *vars);
void			hud_destroy(t_vars *vars);

// objects
void			raytrace(t_vars *vars);
void			render(t_vars *vars);
t_object		*init_objects(void);
int				test_sphere(t_ray *ray, t_info *info);
int				test_plane(t_ray *ray, t_info *info);
t_vector		diffuse(t_info *info, t_vars *vars);
t_light			*init_lights(void);
t_vector		compute_color(t_vars *vars, t_info *info, t_ray *camera_ray);
t_vector		trace_ray(t_vars *vars, t_ray *ray, int depth);
int				refract_vec(t_vector d, t_vector n, float ior, t_vector *out);
t_ray			build_refract_ior(t_info *info, t_ray *in_ray, float ior);
t_vector		glass_tint(t_vector base_color);
t_vector		shadow_atten(t_light *light, t_object *objects, t_info *info);
t_vector		specular_highlight(t_info *info, t_vars *vars,
					t_ray *camera_ray);
int				test_cylinder(t_ray *ray, t_info *info);
int				test_cone(t_ray *ray, t_info *info);
int				test_triangle(t_ray *ray, t_info *info);
int				test_half_sphere(t_ray *ray, t_info *info);
int				test_disk(t_ray *ray, t_info *info);
int				test_paraboloid(t_ray *ray, t_info *info);
int				test_torus(t_ray *ray, t_info *info);
int				point_in_neg(t_vector p, t_object *objects);
int				csg_carve_hit(t_ray *ray, t_object *objects, t_info *info);
t_ray			stereo_eye_ray(t_vars *vars, float nx, float ny,
					float eye_sign);
t_vector		trace_stereo_pixel(t_vars *vars, t_norm1 *norm);
t_vector		jitter_light_pos(t_light *light, unsigned int *rng);
void			cycle_stereo(t_vars *vars);
int				calculate_props(int min_index, t_vector *poi,
					t_info *info, t_vector *vhat);
int				cone_calculate_props(int min_index, t_vector *poi,
					t_info *info, t_vector *vhat);

void			calculate_light_intensity(t_info *info, t_vars *vars,
					t_ray *camera_ray, t_norm6 *norm);

#endif