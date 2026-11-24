#include "world.h"

World::World(GLuint vertexLoc, GLuint faceLoc,
	     GLuint modelLoc, vec4 pos,
	     GLfloat theta_x, GLfloat theta_y, GLfloat theta_z,
	     GLfloat scale_x, GLfloat scale_y, GLfloat scale_z)
  : vertex_loc{vertexLoc}, face_loc{faceLoc},
    model_loc{modelLoc}
{
  const vec4 wallPts[8] =
    { vec4(-100.0, -100.0, 10.0, 1.0), vec4(100.0, -100.0, 10.0, 1.0),
      vec4(100.0, 100.0, 10.0, 1.0), vec4(-100.0, 100.0, 10.0, 1.0),
      vec4(-100.0, -100.0, -5.0, 1.0), vec4(100.0, -100.0, -5.0, 1.0),
      vec4(100.0, 100.0, -5.0, 1.0), vec4(-100.0, 100.0, -5.0, 1.0)
    };

  const GLuint walls[4][4] =
    {
      {0,1,5,4},  // back
      {2,3,7,6},  // front
      {2,6,5,1},  // left
      {0,4,7,3}   // right
    };

  const vec4 groundPts[4] =
    { vec4(-100, -100.0, -5.0, 1.0), vec4(100, -100.0, -5.0, 1.0),
      vec4(100, 100.0, -5.0, 1.0), vec4(-100, 100.0, -5.0, 1.0)
    };

  const GLuint ground[4] = {0, 1, 2, 3};
  
  glGenVertexArrays(2, vao);
  glGenBuffers(2, buffer);

  glBindVertexArray(vao[0]);
  glBindBuffer(GL_ARRAY_BUFFER, buffer[0]);
  glBufferData(GL_ARRAY_BUFFER, sizeof(wallPts), wallPts, GL_STATIC_DRAW);
  glEnableVertexAttribArray(vertex_loc);
  glVertexAttribPointer(vertex_loc, 4, GL_FLOAT, GL_FALSE, 0,
			  BUFFER_OFFSET(0));

  glGenBuffers(4, ebo);
  for (int i = 0; i < 4; i++) {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, 4*sizeof(GLuint), walls[i], GL_STATIC_DRAW);
  }

  glBindVertexArray(vao[1]);
  glBindBuffer(GL_ARRAY_BUFFER, buffer[1]);
  glBufferData(GL_ARRAY_BUFFER, sizeof(groundPts), groundPts, GL_STATIC_DRAW);
  glEnableVertexAttribArray(vertex_loc);
  glVertexAttribPointer(vertex_loc, 4, GL_FLOAT, GL_FALSE, 0,
			BUFFER_OFFSET(0));


  model = Translate(pos)
    * RotateX(theta_x) * RotateY(theta_y) * RotateZ(theta_z)
    * Scale(scale_x, scale_y, scale_z);
}

World::~World()
{
  glDeleteVertexArrays(2, vao);
  glDeleteBuffers(2, buffer);
  glDeleteBuffers(4, ebo);
}


void World::draw() const
{
  glUniformMatrix4fv(model_loc, 1, GL_TRUE, model);

  vec4 groundColor = vec4(0.0, 1.0, 0.0, 1.0);
  glUniform4fv(face_loc, 1, groundColor);
  glBindVertexArray(vao[1]);
  glDrawArrays(GL_TRIANGLE_FAN, 0, 4);

  vec4 wallColor = vec4(1.0, 0.0, 0.0, 1.0);
  glUniform4fv(face_loc, 1, wallColor);
  glBindVertexArray(vao[0]);
  for (int i = 0; i < 4; i++) {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);
    glDrawElements(GL_TRIANGLE_FAN, 4, GL_UNSIGNED_INT, nullptr);
  }
}

