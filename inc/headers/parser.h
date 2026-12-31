/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "scene.h"

int		check_args(int argc, char **argv);
int		parse_scene(char *path, t_scene *scene);
int		parse_line(char *line, t_scene *scene);
int		parse_float(char *s, double *out);
int		parse_int(char *s, int *out);
int		parse_rgb(char *s, t_color *out);
int		parse_vec3(char *s, t_vec3 *out);
int		parse_unit_vec(char *s, t_vec3 *out);
int		parse_ambient(char **tok, t_scene *scene);
int		parse_camera(char **tok, t_scene *scene);
int		parse_light(char **tok, t_scene *scene);
int		parse_sphere(char **tok, t_scene *scene);
int		parse_plane(char **tok, t_scene *scene);
int		parse_cylinder(char **tok, t_scene *scene);
int		parse_material(char **tok, int start, t_object *obj);
int		scene_complete(t_scene *scene);

#endif
