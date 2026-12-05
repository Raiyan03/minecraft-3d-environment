#include <Angel.h>
#include <vector>

#ifndef BUILDING_H
#define BUILDING_H

using namespace std;

//A box given by its min and max corners. Used for drawing and collision
struct Box
{
  vec3 lo, hi;
  vec4 colour;
};

//Single-story building with an archway, a flat roof and a light bulb
class Building
{
public:
  //centre: middle of the building on the ground
  Building(GLuint vertexLoc, GLuint faceLoc, GLuint modelLoc, vec4 centre);
  ~Building();

  //drawRoof: false hides the roof (overhead view).
  void draw(bool drawRoof = true) const;

  //True if a character at pos with this radius and height hits a wall
  bool collides(vec4 pos, GLfloat radius, GLfloat height) const;

  //Sends the bulb's light to the shader program
  void setLighting(GLuint program);

  vec4 getLightPosition() const;

private:
  GLuint vao, buffer, ebo[6];
  GLuint vertex_loc, face_loc, model_loc;
  GLint unlit_loc;

  vector<Box> walls;
  Box roof, bulb;
  vec4 light_pos;
  vec3 interior_lo, interior_hi;

  void drawBox(const Box& b) const;
};

#endif