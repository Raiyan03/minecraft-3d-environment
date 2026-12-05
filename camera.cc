#include "camera.h"

Camera::Camera(GLuint viewLoc, GLuint projLoc,
  vec4 eye, vec4 at, vec4 up,
  GLfloat fovy, GLfloat aspect,
  GLfloat znear, GLfloat zfar)
  : view_loc(viewLoc), proj_loc(projLoc),
    eye_pos(eye), at_pos(at), up_dir(up)
{
  proj_mat = Perspective(fovy, aspect, znear, zfar);
}

Camera::~Camera()
{
  
}

void Camera::sendToShader() const
{
  vec3 eye(eye_pos.x, eye_pos.y, eye_pos.z);
  vec3 at(at_pos.x, at_pos.y, at_pos.z);
  vec3 up(up_dir.x, up_dir.y, up_dir.z);

  //Camera coordinate axes.
  vec3 n = normalize(eye - at);
  vec3 u = normalize(cross(up, n));
  vec3 v = normalize(cross(n, u));

  mat4 rotation(  //Camera rotation matrix
    vec4(u.x, u.y, u.z, 0.0),
    vec4(v.x, v.y, v.z, 0.0),
    vec4(n.x, n.y, n.z, 0.0),
    vec4(0.0, 0.0, 0.0, 1.0)
  );

  mat4 view_mat = rotation * Translate(-eye.x, -eye.y, -eye.z); //Viewing transformation

  glUniformMatrix4fv(view_loc, 1, GL_TRUE, view_mat);
  glUniformMatrix4fv(proj_loc, 1, GL_TRUE, proj_mat);
}

void Camera::setPerspective(GLfloat fovy, GLfloat aspect,
  GLfloat znear, GLfloat zfar)
{
    proj_mat = Perspective(fovy, aspect, znear, zfar);
}

void Camera::setView(vec4 eye, vec4 at, vec4 up) //Update camera position, target and up direction
{
  eye_pos = eye;
  at_pos = at;
  up_dir = up;
}

void Camera::setOrthographic(GLfloat left, GLfloat right, //Set ortho clipping volume
  GLfloat bottom, GLfloat top,
  GLfloat znear, GLfloat zfar)
{
  proj_mat = Ortho(left, right, bottom, top,
    znear, zfar);
}