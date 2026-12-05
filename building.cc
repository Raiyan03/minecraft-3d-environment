#include "building.h"

static GLfloat clampf(GLfloat v, GLfloat lo, GLfloat hi)
{
  return v < lo ? lo : (v > hi ? hi : v);
}

Building::Building(GLuint vertexLoc, GLuint faceLoc, GLuint modelLoc,
    vec4 centre)
    : vertex_loc{vertexLoc}, face_loc{faceLoc}, model_loc{modelLoc},
      unlit_loc{-1}
{
  const GLfloat width = 12, depth = 12, height = 6.5, thick = 0.5;
  const GLfloat archW = 4, archH = 5;

  GLfloat x0 = centre.x - width / 2, x1 = centre.x + width / 2;
  GLfloat z0 = centre.z - depth / 2, z1 = centre.z + depth / 2;
  GLfloat aL = centre.x - archW / 2, aR = centre.x + archW / 2;

  vec4 wallColour(0.65, 0.65, 0.67, 1.0);
  vec4 roofColour(0.38, 0.38, 0.40, 1.0);
  vec4 bulbColour(1.0, 0.92, 0.6, 1.0);

  //Back, left, right, front-left, front-right, and the lintel over the arch
  walls = {
    { vec3(x0, 0, z0),             vec3(x1, height, z0 + thick), wallColour },
    { vec3(x0, 0, z0),             vec3(x0 + thick, height, z1), wallColour },
    { vec3(x1 - thick, 0, z0),     vec3(x1, height, z1),         wallColour },
    { vec3(x0, 0, z1 - thick),     vec3(aL, height, z1),         wallColour },
    { vec3(aR, 0, z1 - thick),     vec3(x1, height, z1),         wallColour },
    { vec3(aL, archH, z1 - thick), vec3(aR, height, z1),         wallColour }
  };

  //Flat roof that overhangs the walls a little
  roof = { vec3(x0 - 0.4f, height, z0 - 0.4f),
           vec3(x1 + 0.4f, height + 0.6f, z1 + 0.4f), roofColour };

  //Bulb hanging from the ceiling
  light_pos = vec4(centre.x, height - 1, centre.z, 1);
  bulb = { vec3(light_pos.x - 0.3f, light_pos.y - 0.3f, light_pos.z - 0.3f),
           vec3(light_pos.x + 0.3f, light_pos.y + 0.3f, light_pos.z + 0.3f),
           bulbColour };

  //Inside of the room; the bulb only lights this area
  interior_lo = vec3(x0 + thick - 0.05f, -0.05f, z0 + thick - 0.05f);
  interior_hi = vec3(x1 - thick + 0.05f, height + 0.05f, z1 - thick + 0.05f);

  const vec4 point[8] =
  {
    vec4(-0.5, -0.5, -0.5, 1.0), vec4( 0.5, -0.5, -0.5, 1.0),
    vec4( 0.5, -0.5,  0.5, 1.0), vec4(-0.5, -0.5,  0.5, 1.0),
    vec4(-0.5,  0.5, -0.5, 1.0), vec4( 0.5,  0.5, -0.5, 1.0),
    vec4( 0.5,  0.5,  0.5, 1.0), vec4(-0.5,  0.5,  0.5, 1.0)
  };

  const GLuint face[6][4] =
  {
    {0, 1, 2, 3}, {7, 6, 5, 4}, {0, 4, 5, 1},
    {3, 2, 6, 7}, {1, 5, 6, 2}, {0, 3, 7, 4}
  };

  glGenVertexArrays(1, &vao);
  glGenBuffers(1, &buffer);

  glBindVertexArray(vao);
  glBindBuffer(GL_ARRAY_BUFFER, buffer);
  glBufferData(GL_ARRAY_BUFFER, sizeof(point), point, GL_STATIC_DRAW);

  glEnableVertexAttribArray(vertex_loc);
  glVertexAttribPointer(vertex_loc, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  glGenBuffers(6, ebo);
  for (int i = 0; i < 6; i++)
  {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(face[i]), face[i], GL_STATIC_DRAW);
  }

  glBindVertexArray(0);
}

Building::~Building()
{
  glDeleteVertexArrays(1, &vao);
  glDeleteBuffers(1, &buffer);
  glDeleteBuffers(6, ebo);
}

//Draws one box by scaling and moving the unit cube
void Building::drawBox(const Box& b) const
{
  vec3 size = b.hi - b.lo;
  vec3 mid = (b.lo + b.hi) * 0.5f;

  mat4 model = Translate(mid.x, mid.y, mid.z) * Scale(size.x, size.y, size.z);
  glUniformMatrix4fv(model_loc, 1, GL_TRUE, model);

  const GLfloat shade[6] = { 0.55, 1.0, 0.90, 0.80, 0.70, 0.75 };

  for (int i = 0; i < 6; i++)
  {
    vec4 colour(b.colour.x * shade[i], b.colour.y * shade[i],
                b.colour.z * shade[i], b.colour.w);
    glUniform4fv(face_loc, 1, colour);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);
    glDrawElements(GL_TRIANGLE_FAN, 4, GL_UNSIGNED_INT, nullptr);
  }
}

void Building::draw(bool drawRoof) const
{
  glBindVertexArray(vao);

  for (const Box& b : walls)
    drawBox(b);

  if (drawRoof)
    drawBox(roof);

  //The bulb is drawn without lighting so it glows
  glUniform1i(unlit_loc, GL_TRUE);
  drawBox(bulb);
  glUniform1i(unlit_loc, GL_FALSE);

  glBindVertexArray(0);
}

//Circle vs box on the ground for each wall. Walls above the head are skipped
bool Building::collides(vec4 pos, GLfloat radius, GLfloat height) const
{
  for (const Box& b : walls)
  {
    if (b.lo.y >= pos.y + height)
      continue;

    GLfloat dx = pos.x - clampf(pos.x, b.lo.x, b.hi.x);
    GLfloat dz = pos.z - clampf(pos.z, b.lo.z, b.hi.z);

    if (dx * dx + dz * dz < radius * radius)
      return true;
  }
  return false;
}

void Building::setLighting(GLuint program)
{
  const vec3 bulbLight(0.6, 0.5, 0.3);  //weaker than the sun

  unlit_loc = glGetUniformLocation(program, "uUnlit");

  glUniform4fv(glGetUniformLocation(program, "uBulbPos"), 1, light_pos);
  glUniform3fv(glGetUniformLocation(program, "uBulbLight"), 1, bulbLight);
  glUniform3fv(glGetUniformLocation(program, "uInteriorMin"), 1, interior_lo);
  glUniform3fv(glGetUniformLocation(program, "uInteriorMax"), 1, interior_hi);
  glUniform1i(unlit_loc, GL_FALSE);
}

vec4 Building::getLightPosition() const
{
  return light_pos;
}