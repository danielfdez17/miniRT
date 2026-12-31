/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include <stdlib.h>
# include <unistd.h>
# include <fcntl.h>
# include <stdio.h>
# include <math.h>
# include "libft.h"
# include "MLX42.h"
# include "vector.h"
# include "scene.h"
# include "parser.h"
# include "render.h"
# ifdef BONUS
#  include "minirt_bonus.h"
# endif

# define WIN_W 800
# define WIN_H 600
# define EPSILON 1e-4
# define RT_PI 3.14159265358979323846

typedef struct s_minirt
{
	t_scene		scene;
	mlx_t		*mlx;
	mlx_image_t	*img;
}	t_minirt;

int		rt_error(char *msg);
int		str_eq(char *a, char *b);
char	*trim_newline(char *line);
char	**split_ws(char *s);
int		token_count(char **tokens);
int		ends_with_rt(char *path);
double	deg_to_rad(double deg);
double	rt_clamp(double v, double min, double max);
int		init_window(t_minirt *rt);
void	close_minirt(t_minirt *rt);

#endif
