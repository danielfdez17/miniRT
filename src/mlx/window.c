/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	key_hook(mlx_key_data_t keydata, void *param)
{
	t_minirt	*rt;

	rt = param;
	if (keydata.key == MLX_KEY_ESCAPE && keydata.action == MLX_PRESS)
		mlx_close_window(rt->mlx);
}

static void	close_hook(void *param)
{
	t_minirt	*rt;

	rt = param;
	mlx_close_window(rt->mlx);
}

void	close_minirt(t_minirt *rt)
{
	scene_free(&rt->scene);
	if (rt->mlx)
		mlx_terminate(rt->mlx);
	rt->mlx = NULL;
	rt->img = NULL;
}

int	init_window(t_minirt *rt)
{
	rt->mlx = mlx_init(WIN_W, WIN_H, "miniRT", false);
	if (!rt->mlx)
		return (rt_error("Failed to initialize MLX"));
	rt->img = mlx_new_image(rt->mlx, WIN_W, WIN_H);
	if (!rt->img)
		return (rt_error("Failed to create MLX image"));
	if (mlx_image_to_window(rt->mlx, rt->img, 0, 0) < 0)
		return (rt_error("Failed to display MLX image"));
	mlx_key_hook(rt->mlx, key_hook, rt);
	mlx_close_hook(rt->mlx, close_hook, rt);
	return (0);
}
