#include "world.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

World::World(GLuint vertexLoc, GLuint faceLoc,
    GLuint modelLoc, GLint texCoordLoc, GLint useTextureLoc, GLint normalMatLoc, GLint normalVecLoc, vec4 pos,
    GLfloat theta_x, GLfloat theta_y, GLfloat theta_z, GLfloat scale_x, GLfloat scale_y, GLfloat scale_z)
    : vertex_loc{vertexLoc}, face_loc{faceLoc}, model_loc{modelLoc}, half_size{20.0f},
    use_texture_loc{useTextureLoc}, normal_mat_loc{normalMatLoc}, normal_vec_loc{normalVecLoc}
{
  const GLfloat worldSize = half_size;
  const GLfloat wallHeight = 3.0f;

  const vec4 wallPts[8] = //Vertexes for the world border
  {
    //Bottom vertices
    vec4(-worldSize, 0, -worldSize, 1),
    vec4( worldSize, 0, -worldSize, 1),
    vec4( worldSize, 0,  worldSize, 1),
    vec4(-worldSize, 0,  worldSize, 1),

    //Top vertices
    vec4(-worldSize, wallHeight, -worldSize, 1),
    vec4( worldSize, wallHeight, -worldSize, 1),
    vec4( worldSize, wallHeight,  worldSize, 1),
    vec4(-worldSize, wallHeight,  worldSize, 1)
  };
  const GLuint walls[4][4] =
  {
    {0, 1, 5, 4},  //Negative Z wall
    {2, 3, 7, 6},  //Positive Z wall
    {1, 2, 6, 5},  //Positive X wall
    {3, 0, 4, 7}   //Negative X wall
  };
  const vec4 groundPts[4] =
  {
    vec4(-worldSize, 0, -worldSize, 1),
    vec4(-worldSize, 0,  worldSize, 1),
    vec4( worldSize, 0,  worldSize, 1),
    vec4( worldSize, 0, -worldSize, 1)
  };
  //For lighting calcs
  for (int i = 0; i < 8; i++) wallPoints[i] = wallPts[i];
  for (int i = 0; i < 4; i++) {
    groundPoints[i] = groundPts[i];
    for (int j = 0; j < 4; j++) {
      wallWalls[i][j] = walls[i][j];
    }
  }

  const vec2 groundTexCoords[4] = //texCoords for grass/ground texture
  {
    vec2(0.0, 0.0),
    vec2(0.0, 40.0),
    vec2(40.0, 40.0),
    vec2(40.0, 0.0)
  };

  glGenVertexArrays(2, vao);
  glGenBuffers(2, buffer);

  //Wall vertex array and buffer.
  glBindVertexArray(vao[0]);
  glBindBuffer(GL_ARRAY_BUFFER, buffer[0]);
  glBufferData(GL_ARRAY_BUFFER, sizeof(wallPts), wallPts, GL_STATIC_DRAW);
  glEnableVertexAttribArray(vertex_loc);

  glVertexAttribPointer(vertex_loc, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  //Element buffers for the four walls
  glGenBuffers(4, ebo);
  for (int i = 0; i < 4; i++)
  {
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(walls[i]), walls[i], GL_STATIC_DRAW);
    wallNormals[i] = computeWallNormals(i);
  }

  //Ground vertex array and buffer.
  glBindVertexArray(vao[1]);
  glBindBuffer(GL_ARRAY_BUFFER, buffer[1]);
  glBufferData(GL_ARRAY_BUFFER, sizeof(groundPts), groundPts, GL_STATIC_DRAW);
  glEnableVertexAttribArray(vertex_loc);
  glVertexAttribPointer(vertex_loc, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

  groundNormal = normalize(cross(groundPts[1]-groundPts[0], groundPts[2]-groundPts[0])); //Calc ground normal for lighting

  //Texture coord buffers
  glGenBuffers(1, &texCoordBuffer);
  glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffer);
  glBufferData(GL_ARRAY_BUFFER, sizeof(groundTexCoords), groundTexCoords, GL_STATIC_DRAW);

  glEnableVertexAttribArray(texCoordLoc);
  glVertexAttribPointer(texCoordLoc, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
  int width, height, channels; //Image property variables
  unsigned char* image = stbi_load("grass.png", &width, &height, &channels, 4); //load grass texture
  
  if (image == nullptr) {  //Check if image loaded successfully
    std::cerr << "Grass texture loading failed." << std::endl;
    exit(EXIT_FAILURE);
  }

  //Gen and bind tex object
  glGenTextures(1, &grassTexture);
  glBindTexture(GL_TEXTURE_2D, grassTexture);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); //Use point sampling to maintain minecrafty look
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
  
  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);

  stbi_image_free(image);

  glBindTexture(GL_TEXTURE_2D, 0); //unbind texture

  //World model transformation.
  model = Translate(pos) * RotateX(theta_x) * RotateY(theta_y) 
    * RotateZ(theta_z) * Scale(scale_x, scale_y, scale_z);

  glBindVertexArray(0);
}

void World::setLighting(GLuint program, vec4 specDiff, vec4 amb)
{
  GLint lightPosLoc, lightAmbLoc, lightDiffLoc, lightSpecLoc, shininessLoc;
  
  const vec4 lightPos(sunPos);
  const vec3 lightAmbient(amb.x, amb.y, amb.z);
  const vec3 lightDiffuse(specDiff.x, specDiff.y, specDiff.z);
  const vec3 lightSpecular(specDiff.x, specDiff.y, specDiff.z);
  const GLfloat shininess = 20;
  
  lightPosLoc =  glGetUniformLocation(program, "uLightPos");
  lightAmbLoc =  glGetUniformLocation(program, "uLightAmbient");
  lightDiffLoc =  glGetUniformLocation(program, "uLightDiffuse");
  lightSpecLoc =  glGetUniformLocation(program, "uLightSpecular");
  shininessLoc =  glGetUniformLocation(program, "uShininess");

  //load light material properties into uniform variables since they don't change for each face
  glUniform4fv(lightPosLoc, 1, lightPos);
  glUniform3fv(lightAmbLoc, 1, lightAmbient);
  glUniform3fv(lightDiffLoc, 1, lightDiffuse);
  glUniform3fv(lightSpecLoc, 1, lightSpecular);
  glUniform1f(shininessLoc, shininess);
}

void World::moveSun() {
  sunMove = !sunMove;
  if (sunMove) {
    sunPos = vec4(0, 20, 0, 1);
  }
  else {
    sunPos = vec4(15, 20, 15, 1);
  }
}

vec3 World::computeWallNormals(int face_i) {  //Compute normals for lighting calcs
  vec4 p[3];

  for (int i = 0; i < 3; i++) {
    p[i] = wallPoints[wallWalls[face_i][i]];
  }
  return normalize(cross(p[1]-p[0], p[2]-p[0]));
}

World::~World()
{
  glDeleteVertexArrays(2, vao);
  glDeleteBuffers(2, buffer);
  glDeleteBuffers(4, ebo);
  glDeleteBuffers(1, &texCoordBuffer);
  glDeleteTextures(1, &grassTexture);  
}

void World::draw() const  //Render the world
{
  glUniformMatrix4fv(model_loc, 1, GL_TRUE, model);
  mat3 normalMat = Normal(model);
  glUniformMatrix3fv(normal_mat_loc, 1, GL_TRUE, normalMat);
  glUniform3fv(normal_vec_loc, 1, groundNormal);

  //Draw grass textured ground
  glUniform1i(use_texture_loc, GL_TRUE); //Enable texture mapping for ground
  glActiveTexture(GL_TEXTURE0); //Activate texture unit 0/bind grass texture
  glBindTexture(GL_TEXTURE_2D, grassTexture);
  glBindVertexArray(vao[1]);
  glDrawArrays(GL_TRIANGLE_FAN, 0, 4);  //Draw ground w grass texture

  glUniform1i(use_texture_loc, GL_FALSE); //Disable texture mapping for what remains
  glBindTexture(GL_TEXTURE_2D, 0); //Unbind texture

  vec4 wallColor(1.0, 0.0, 0.0, 1.0); //Draw red boundary walls
  glUniform4fv(face_loc, 1, wallColor);

  glBindVertexArray(vao[0]);

  for (int i = 0; i < 4; i++) {
    glUniform3fv(normal_vec_loc, 1, wallNormals[i]);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);
    glDrawElements(GL_TRIANGLE_FAN, 4, GL_UNSIGNED_INT, nullptr);
  }

  glBindVertexArray(0);
}

bool World::contains(vec4 pos, GLfloat radius) const
{
  return pos.x - radius > -half_size && pos.x + radius < half_size
      && pos.z - radius > -half_size && pos.z + radius < half_size;
}