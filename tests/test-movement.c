#include "./tests.h"
#include "../includes/miniRT.h"

// Moving forward should push origin along the camera's direction.
int	should_move_camera_forward(void)
{
	t_camera	cam;
	t_vec3		expected;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(0, 0, 0);
	cam.direction = vec3(0, 0, 1);
	move_camera(&cam, 5.0);
	expected = vec3(0, 0, 5);
	if (vec3_almost_equal(cam.origin, expected) == EXIT_SUCCESS
		&& vec3_almost_equal(cam.direction, vec3(0, 0, 1)) == EXIT_SUCCESS)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

// Moving backward should push origin opposite to the camera's direction.
int	should_move_camera_backward(void)
{
	t_camera	cam;
	t_vec3		expected;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(0, 0, 0);
	cam.direction = vec3(0, 0, 1);
	move_camera(&cam, -5.0);
	expected = vec3(0, 0, -5);
	if (vec3_almost_equal(cam.origin, expected) == EXIT_SUCCESS)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

// Strafing right should push origin along the right vector of the basis.
int	should_strafe_camera_right(void)
{
	t_camera	cam;
	t_vec3		expected;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(0, 0, 0);
	cam.direction = vec3(0, 0, 1);
	// Pela regra da mão direita, o "right" da câmera olhando pra +Z é -X.
	strafe_camera(&cam, 5.0);
	expected = vec3(-5, 0, 0);
	if (vec3_almost_equal(cam.origin, expected) == EXIT_SUCCESS)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

// Strafing left should push origin opposite to the right vector.
int	should_strafe_camera_left(void)
{
	t_camera	cam;
	t_vec3		expected;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(0, 0, 0);
	cam.direction = vec3(0, 0, 1);
	strafe_camera(&cam, -5.0);
	expected = vec3(5, 0, 0);
	if (vec3_almost_equal(cam.origin, expected) == EXIT_SUCCESS)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

// Yaw rotation should rotate direction around the Y axis.
int	should_rotate_yaw(void)
{
	t_camera	cam;
	t_vec3		expected;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(0, 0, 0);
	cam.direction = vec3(0, 0, 1);
	// Giro de +90 graus em Y (yaw) leva (0,0,1) pra (-1,0,0)
	rotate_yaw(&cam, M_PI / 2);
	expected = vec3(-1, 0, 0);
	if (vec3_almost_equal(cam.direction, expected) == EXIT_SUCCESS)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

// Pitch rotation should rotate direction around the X axis.
int	should_rotate_pitch(void)
{
	t_camera	cam;
	t_vec3		expected;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(0, 0, 0);
	cam.direction = vec3(0, 0, 1);
	// Giro de +90° em X (pitch) leva (0,0,1) pra (0,1,0)
	// (a câmera olha pra cima).
	rotate_pitch(&cam, M_PI / 2);
	expected = vec3(0, 1, 0);
	if (vec3_almost_equal(cam.direction, expected) == EXIT_SUCCESS)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

// The camera direction should remain a unit vector after rotations.
int	should_keep_direction_normalized(void)
{
	t_camera	cam;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(0, 0, 0);
	cam.direction = vec3(0, 0, 1);
	rotate_yaw(&cam, M_PI / 4);
	rotate_pitch(&cam, M_PI / 3);
	if (fabs(vec3_length(cam.direction) - 1.0) < 1e-9)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

// Moving and rotating should not affect the origin when yaw/pitch is applied.
int	should_not_change_origin_on_rotation(void)
{
	t_camera	cam;
	t_vec3		original_origin;

	ft_bzero(&cam, sizeof(cam));
	cam.origin = vec3(1, 2, 3);
	cam.direction = vec3(0, 0, 1);
	original_origin = cam.origin;
	rotate_yaw(&cam, M_PI / 4);
	rotate_pitch(&cam, M_PI / 4);
	if (vec3_almost_equal(cam.origin, original_origin) == EXIT_SUCCESS)
		return (EXIT_SUCCESS);
	return (EXIT_FAILURE);
}

int	main(void)
{
	RUN_TEST(should_move_camera_forward);
	RUN_TEST(should_move_camera_backward);
	RUN_TEST(should_strafe_camera_right);
	RUN_TEST(should_strafe_camera_left);
	RUN_TEST(should_rotate_yaw);
	RUN_TEST(should_rotate_pitch);
	RUN_TEST(should_keep_direction_normalized);
	RUN_TEST(should_not_change_origin_on_rotation);
}
