/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SCENE_H
# define SCENE_H

# include "vector.h"
# include "MLX42.h"

typedef enum e_obj_type
{
	OBJ_SPHERE,
	OBJ_PLANE,
	OBJ_CYLINDER,
	OBJ_CONE
}	t_obj_type;

typedef struct s_material
{
	int				checker;
	int				shine;
	mlx_texture_t	*bump;
}	t_material;

typedef struct s_object
{
	t_obj_type	type;
	t_vec3		pos;
	t_vec3		dir;
	double		diameter;
	double		height;
	t_color		color;
	t_material	mat;
}	t_object;

typedef struct s_camera
{
	t_vec3	pos;
	t_vec3	dir;
	t_vec3	right;
	t_vec3	up;
	t_vec3	forward;
	double	fov;
	double	half_w;
	double	half_h;
	int		width;
	int		height;
}	t_camera;

typedef struct s_light
{
	t_vec3	pos;
	double	brightness;
	t_color	color;
}	t_light;

typedef struct s_hit
{
	double		t;
	t_vec3		point;
	t_vec3		normal;
	t_object	*obj;
	int			inside;
}	t_hit;

typedef struct s_scene
{
	int			has_ambient;
	int			has_camera;
	int			has_light;
	double		ambient_ratio;
	t_color		ambient_color;
	t_camera	camera;
	t_light		*lights;
	int			light_count;
	t_object	*objects;
	int			obj_count;
}	t_scene;

void	scene_init(t_scene *scene);
void	scene_free(t_scene *scene);
int		scene_add_object(t_scene *scene, t_object obj);
int		scene_add_light(t_scene *scene, t_light light);

#endif
