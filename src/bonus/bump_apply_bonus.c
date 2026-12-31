/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bump_apply_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: danfern3 <danfern3@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 08:20:00 by danfern3          #+#    #+#             */
/*   Updated: 2026/12/31 08:20:00 by danfern3         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	perturb_normal(t_hit *hit, double du, double dv)
{
	t_vec3	tng;
	t_vec3	bit;

	tng = tangent_from_normal(hit->normal);
	bit = vec_cross(hit->normal, tng);
	hit->normal = vec_norm(vec_add(hit->normal,
				vec_add(vec_scale(tng, du), vec_scale(bit, dv))));
}

static void	bump_grad(t_hit *hit, double *du, double *dv)
{
	mlx_texture_t	*tex;
	double			u;
	double			v;
	int				x;
	int				y;

	tex = hit->obj->mat.bump;
	hit_uv(hit, &u, &v);
	x = (int)(u * (tex->width - 1));
	y = (int)(v * (tex->height - 1));
	*du = sample_h(tex, x + 1, y) - sample_h(tex, x - 1, y);
	*dv = sample_h(tex, x, y + 1) - sample_h(tex, x, y - 1);
}

void	apply_bump(t_hit *hit)
{
	double	du;
	double	dv;

	if (!hit->obj->mat.bump)
		return ;
	bump_grad(hit, &du, &dv);
	perturb_normal(hit, du, dv);
}
