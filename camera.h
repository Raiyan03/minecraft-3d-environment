#include <Angel.h>

#ifndef CAMERA_H
#define CAMERA_H

using namespace std;

class Camera
{
public:
  Camera(GLuint viewLoc, GLuint projLoc,
    vec4 eye, vec4 at, vec4 up,
    GLfloat fovy, GLfloat aspect,
    GLfloat znear, GLfloat zfar);

  ~Camera();

  void setPerspective(GLfloat fovy, GLfloat aspect,
    GLfloat znear, GLfloat zfar);

  void sendToShader() const;
  void setView(vec4 eye, vec4 at, vec4 up);

  void setOrthographic(GLfloat left, GLfloat right,
    GLfloat bottom, GLfloat top,
    GLfloat znear, GLfloat zfar);

private:
    GLuint view_loc, proj_loc;
    vec4 eye_pos, at_pos, up_dir;
    mat4 proj_mat;
};

#endif