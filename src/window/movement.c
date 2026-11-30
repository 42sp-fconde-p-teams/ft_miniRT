/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: thfernan <thfernan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/28 10:46:32 by thfernan          #+#    #+#             */
/*   Updated: 2026/11/29 23:12:59 by thfernan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/miniRT.h"

// Move the camera forward or backward.
void	move_camera(t_camera *cam, double speed)
{
	t_vec3	forward;

	forward = vec3_normalize(cam->direction);
	cam->origin = vec3_add(cam->origin, vec3_mul(forward, speed));
}

// Move the camera sideways (strafe).
void	strafe_camera(t_camera *cam, double speed)
{
	t_camera_basis	basis;

	compute_camera_basis(*cam, &basis);
	cam->origin = vec3_add(cam->origin, vec3_mul(basis.right, speed));
}

// Rotate the camera on the y-axis.
void	rotate_yaw(t_camera *cam, double angle)
{
	double	cos_a;
	double	sin_a;
	t_vec3	new_dir;

	cos_a = cos(angle);
	sin_a = sin(angle);
	new_dir.x = cam->direction.x * cos_a - cam->direction.z * sin_a;
	new_dir.z = cam->direction.x * sin_a + cam->direction.z * cos_a;
	new_dir.y = cam->direction.y;
	cam->direction = vec3_normalize(new_dir);
}

// Rotate the camera on the x-axis.
void	rotate_pitch(t_camera *cam, double angle)
{
	t_camera_basis	basis;
	t_vec3			new_dir;

	compute_camera_basis(*cam, &basis);
	new_dir = vec3_add(
			vec3_mul(basis.forward, cos(angle)),
			vec3_mul(basis.up, sin(angle)));
	cam->direction = vec3_normalize(new_dir);
}
