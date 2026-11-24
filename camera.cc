#include "camera.h"

Camera::Camera(GLuint viewLoc, GLuint projLoc,
	       vec4 eye, vec4 at, vec4 up,
	       int oleft, int oright, int obot, int otop, int oznear,
	       int ozfar)
  : view_loc(viewLoc), proj_loc(projLoc), eye_pos(eye), at_pos(at), up_dir(up)
{
  proj_mat = Ortho(oleft, oright, obot, otop, oznear, ozfar);
}

Camera::~Camera()
{

}

void Camera::moveCam(GLfloat dx, GLfloat dy, GLfloat dz)
{
  eye_pos.x += dx;
  at_pos.x += dx;
  eye_pos.y += dy;
  at_pos.y += dy;
  eye_pos.z += dz;
  at_pos.z += dz;
}

void Camera::turnCam(GLfloat dtheta_x, GLfloat dtheta_y, GLfloat dtheta_z)
{
  mat4 rot = RotateX(dtheta_x) * RotateY(dtheta_y) * RotateZ(dtheta_z);
  vec4 dir = at_pos - eye_pos;
  dir = rot * dir;
  at_pos = eye_pos + dir;
}

void Camera::sendToShader() const
{
  mat4 view_mat = LookAt(eye_pos, at_pos, up_dir);
  glUniformMatrix4fv(view_loc, 1, GL_TRUE, view_mat);
  glUniformMatrix4fv(proj_loc, 1, GL_TRUE, proj_mat);
}
