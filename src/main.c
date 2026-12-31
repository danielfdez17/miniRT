/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 09:11:08 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	main(int argc, char **argv)
{
	t_minirt	rt;

	ft_bzero(&rt, sizeof(t_minirt));
	if (check_args(argc, argv))
		return (1);
	scene_init(&rt.scene);
	if (parse_scene(argv[1], &rt.scene))
	{
		scene_free(&rt.scene);
		return (1);
	}
	if (init_window(&rt))
	{
		close_minirt(&rt);
		return (1);
	}
	render_scene(&rt.scene, rt.img);
	mlx_loop(rt.mlx);
	close_minirt(&rt);
	return (0);
}
