#include <Angel.h>

#ifndef WORLD_H
#define WORLD_H

using namespace std;

class World
{
public:
  World(GLuint vertexLoc, GLuint faceLoc, GLuint modelLoc, GLint texCoordLoc, GLint useTextureLoc, GLint normalMatLoc, GLint normalVecLoc,
	  vec4 pos, GLfloat theta_x = 0, GLfloat theta_y = 0, GLfloat theta_z = 0, GLfloat scale_x = 1, GLfloat scale_y = 1, GLfloat scale_z = 1);
  ~World();

  void setLighting(GLuint program, vec4 specDiff, vec4 amb);
  vec3 computeWallNormals(int face_i);
  void draw() const;
  void moveSun();

  bool contains(vec4 pos, GLfloat radius) const;
  

private:
  GLuint vao[2], buffer[2], ebo[4];
  GLuint texCoordBuffer;    //Stores ID of buffer containing ground's texture coordinates
  GLuint grassTexture;    //Stores ID of grass texture
  GLint use_texture_loc, normal_mat_loc, normal_vec_loc;  
  mat4 model;
  GLuint vertex_loc, face_loc, model_loc;
  GLfloat half_size;
  vec4 wallPoints[8], groundPoints[4];
  GLuint wallWalls[4][4];
  vec3 wallNormals[4];
  vec3 groundNormal;
  vec4 sunPos = vec4(0, 20, 0, 1);
  bool sunMove = false;
};

#endif