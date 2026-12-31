/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "scene.h"
# include "MLX42.h"

typedef struct s_quad
{
	double	a;
	double	b;
	double	c;
}	t_quad;

void	setup_camera(t_camera *cam, int width, int height);
t_ray	camera_ray(t_camera *cam, int x, int y);
int		solve_quadratic(t_quad q, double *t0, double *t1);
int		hit_sphere(t_ray ray, t_object *obj, t_hit *hit);
int		hit_plane(t_ray ray, t_object *obj, t_hit *hit);
int		hit_cylinder(t_ray ray, t_object *obj, t_hit *hit);
int		hit_cyl_caps(t_ray ray, t_object *obj, t_hit *hit);
int		hit_object(t_ray ray, t_object *obj, t_hit *hit);
int		closest_hit(t_scene *scene, t_ray ray, t_hit *hit);
int		in_shadow(t_scene *scene, t_hit *hit, t_light *light);
t_color	shade_hit(t_scene *scene, t_ray ray, t_hit *hit);
t_color	trace_ray(t_scene *scene, t_ray ray);
void	render_scene(t_scene *scene, mlx_image_t *img);
void	set_face_normal(t_ray ray, t_hit *hit);

#endif
