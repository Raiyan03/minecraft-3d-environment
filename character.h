#ifndef CHARACTER_H
#define CHARACTER_H

#include <Angel.h>

using namespace std;

class Character
{
public:
  Character(GLuint vertexLoc, GLuint faceLoc, GLuint modelLoc, GLint texCoordLoc, 
            GLint useTextureLoc, const char* skinFile, vec4 pos, GLfloat theta_x = 0,
            GLfloat theta_y = 0, GLfloat theta_z = 0, GLfloat scale_x = 1,
            GLfloat scale_y = 1, GLfloat scale_z = 1);

  ~Character();

  void draw() const;
  void next_colour();

  void moveCharacter(vec4 delta);
  void turnCharacter(GLfloat dtheta_x, GLfloat dtheta_y, GLfloat dtheta_z);
  void setJointAngles(GLfloat head, GLfloat leftArm, GLfloat rightArm,
                      GLfloat leftLeg, GLfloat rightLeg);

  vec4 getForward() const;
  vec4 getPosition() const;
  GLfloat getRadius() const;
  GLfloat getHeight() const;

private:
    GLuint vao;
    GLuint buffer;

    GLuint skinTexture; //Stores characters' skin texture ID
    GLint use_texture_loc; //Stores uniform location for texture mapping

    GLuint texCoordBuffers[6]; //Texture coordinate buffers for the 6 body parts
    GLint tex_coord_loc; //Texture coordinate's attribute location

    GLuint vertex_loc;
    GLuint face_loc;
    GLuint model_loc;

    //Generic character transformations
    vec4 position;
    vec3 rotation;
    vec3 scale;

    //Individual joint rotations
    GLfloat headAngle;
    GLfloat leftArmAngle;
    GLfloat rightArmAngle;
    GLfloat leftLegAngle;
    GLfloat rightLegAngle;

    int color_index;

    void drawPart(const mat4& model,
                  const vec4& colour,
                  int texturePart = -1) const;
};

#endif