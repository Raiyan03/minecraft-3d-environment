#include <Angel.h>

#ifndef WORLD_H
#define WORLD_H

using namespace std;

class World
{
public:
  World(GLuint vertexLoc, GLuint faceLoc, GLuint modelLoc,
	vec4 pos, GLfloat theta_x = 0, GLfloat theta_y = 0, GLfloat theta_z = 0,
	GLfloat scale_x = 1, GLfloat scale_y = 1, GLfloat scale_z = 1);
  ~World();

  void draw() const;
  

private:
  GLuint vao[2], buffer[2], ebo[4];
  mat4 model;
  GLuint vertex_loc, face_loc, model_loc;
};

#endif