#include <Angel.h>

#ifndef CHARACTER_H
#define CHARACTER_H

using namespace std;

class Character
{
public:
  Character(GLuint vertexLoc, GLuint faceLoc, GLuint modelLoc,
	vec4 pos, GLfloat theta_x = 0, GLfloat theta_y = 0, GLfloat theta_z = 0,
	GLfloat scale_x = 1, GLfloat scale_y = 1, GLfloat scale_z = 1);
  ~Character();

  void next_colour();
  void draw() const;
  void moveCharacter(vec4 delta);
  void turnCharacter(GLfloat dtheta_x, GLfloat dtheta_y, GLfloat dtheta_z);

private:
  GLuint vao[2], buffer[2], ebo[6];
  mat4 model;
  int color_index;
  GLuint vertex_loc, face_loc, model_loc;
};

#endif
