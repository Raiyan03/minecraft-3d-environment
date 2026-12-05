#include <Angel.h>
#include <iostream>
#include <cmath>
#include "camera.h"
#include "character.h"
#include "world.h"
#include "building.h"

using namespace std;

//----------------------------------------------------------------------------
int cameraMode = 1;
GLint normalMatLoc, normalVecLoc; //locations to pass the normal matrix and the normal vector of each face
const int NUM_CHARACTERS = 3;

GLfloat aspectRatio = 1.0;

Character *character[3];
Camera *camera;
World *world;
Building *building;

//For tracking if the buttons are held down
bool movingForward = false;
bool movingBackward = false;
bool turningLeft = false;
bool turningRight = false;

GLfloat walkPhase = 0.0; //This is the current phase of walking
GLfloat npcWalkPhase[NUM_CHARACTERS] = {0.0, 0.0, 0.0}; //Tracks both NPCs walking animation phase
const int NUM_WAYPOINTS = 4;//NPC's walking path number of waypoints

const vec4 npc1Path[] = //Walking path for character [1]
{
  vec4(-3, 0, 8, 1),
  vec4(-10, 0, 8, 1),
  vec4(-10, 0, -2, 1),
  vec4(-3, 0, -2, 1)
};
const vec4 npc2Path[] = //Walking path for character [2]
{
  vec4(3, 0, 8, 1),
  vec4(10, 0, 8, 1),
  vec4(10, 0, 2, 1),
  vec4(3, 0, 2, 1)
};
//Tracks NPC current destination
int npc1Waypoint = 0;
int npc2Waypoint = 0;

vec4 skyColors[8] =  { vec4(0.24, 0.58, 0.96, 1.0),  //noon
      vec4(0.34, 0.62, 0.88, 1.0),
      vec4(0.15, 0.28, 0.52, 1.0),  //sunsetish
      vec4(0.06, 0.11, 0.25, 1.0),
      vec4(0.02, 0.03, 0.09, 1.0),  //midnight
      vec4(0.05, 0.10, 0.22, 1.0),
      vec4(0.18, 0.34, 0.56, 1.0),  //sunriseish
      vec4(0.42, 0.70, 0.96, 1.0)
};
vec4 skyColor = vec4(0.24, 0.58, 0.96, 1.0);  //initial sky color

vec4 sunSpecDif[8] =  { vec4(1.00, 0.99, 0.96, 1.0),  //noon
      vec4(0.90, 0.92, 0.95, 1.0),
      vec4(0.42, 0.50, 0.66, 1.0),  //sunsetish
      vec4(0.20, 0.25, 0.38, 1.0),
      vec4(0.14, 0.18, 0.28, 1.0),  //midnight
      vec4(0.18, 0.23, 0.35, 1.0),
      vec4(0.48, 0.56, 0.70, 1.0),  //sunriseish
      vec4(0.88, 0.92, 0.96, 1.0)
};
vec4 sunAmb[8] =  { vec4(0.30, 0.33, 0.38, 1.0),  //noon
      vec4(0.27, 0.30, 0.35, 1.0),
      vec4(0.13, 0.17, 0.24, 1.0),  //sunsetish
      vec4(0.07, 0.09, 0.15, 1.0),
      vec4(0.05, 0.07, 0.12, 1.0),  //midnight
      vec4(0.07, 0.09, 0.15, 1.0),
      vec4(0.15, 0.19, 0.26, 1.0),  //sunriseish
      vec4(0.26, 0.30, 0.36, 1.0)
};

vec4 mainPos(0, 0, 0, 1);

void init()
{
  GLint faceColourLoc, modelLoc, viewLoc, projLoc;

  // Load and activate shaders
  GLuint program = InitShader("vshader.glsl", "fshader.glsl");
  glUseProgram(program);

  // Get uniform variable locations
  faceColourLoc = glGetUniformLocation(program, "uFaceColour");
  modelLoc = glGetUniformLocation(program, "uModel");
  viewLoc = glGetUniformLocation(program, "uView");
  projLoc = glGetUniformLocation(program, "uProjection");
  normalMatLoc = glGetUniformLocation(program, "uNormalMatrix");
  normalVecLoc = glGetUniformLocation(program, "uNormalVec");

  // Get vertex attribute location
  GLuint loc = glGetAttribLocation(program, "vPosition");

  // Get texture attribute location
  GLint texCoordLoc = glGetAttribLocation(program, "vTexCoord");
  // Get texture uniform locations
  GLint useTextureLoc = glGetUniformLocation(program, "uUseTexture");
  GLint textureMapLoc = glGetUniformLocation(program, "uTextureMap");

  glUniform1i(textureMapLoc, 0); //Set sempler to use texture unit 0
  glUniform1i(useTextureLoc, GL_FALSE); //Texture maping disabled by default

  character[0] = new Character( //This is the user controlled character
      loc, faceColourLoc, modelLoc, 
      texCoordLoc, useTextureLoc, "skin1.png",
      vec4(0, 0, 0, 1)
  );
  character[1] = new Character(
      loc, faceColourLoc, modelLoc,
      texCoordLoc, useTextureLoc, "skin2.png",
      vec4(-3, 0, -2, 1),
      0, 45, 0
  );
  character[2] = new Character(
      loc, faceColourLoc, modelLoc,
      texCoordLoc, useTextureLoc, "skin3.png",
      vec4(3, 0, -2, 1),
      0, -45, 0
  );

  //Temporary different torso colours
  character[1]->next_colour();
  character[2]->next_colour();
  character[2]->next_colour();
  character[0]->setJointAngles(30, 35, -35, -25, 25);

  //Initialize camera
  vec4 eye(0, 4, 8, 1);
  vec4 at(0, 2, 0, 1);
  vec4 up(0, 1, 0, 0);
  camera = new Camera(
    viewLoc, projLoc,
    eye, at, up,
    60.0, 1.0, 0.1, 100.0
  );

  world = new World(  //initializing the world
    loc, faceColourLoc, modelLoc, texCoordLoc, useTextureLoc,
      normalMatLoc, normalVecLoc, vec4(0, 0, 0, 1)
  );

  building = new Building(  //Create the archway building
    loc, faceColourLoc, modelLoc,
    vec4(0, 0, -11, 1)
  );

  glClearColor(skyColor.x, skyColor.y, skyColor.z, skyColor.w);

  //Enable depth testing
  glEnable(GL_DEPTH_TEST);
  glClearDepth(1.0);
  glDepthFunc(GL_LESS);

  world->setLighting(program, sunSpecDif[0], sunAmb[0]);
  building->setLighting(program);
}

//----------------------------------------------------------------------------
//Update the camera according to the selected view.
void updateCamera()
{
  vec4 pos = character[0]->getPosition();
  vec4 forward = character[0]->getForward();

  vec4 eye;
  vec4 at;
  vec4 up;

  switch (cameraMode)
  {
  case 1:
  {
    //Third-person view.
    eye = vec4(
      pos.x - forward.x * 8.0,
      pos.y + 4.0,
      pos.z - forward.z * 8.0,
      1.0
    );

    at = vec4(
      pos.x,
      pos.y + 2.0,
      pos.z,
      1.0
    );

    up = vec4(0, 1, 0, 0);

    camera->setPerspective(
      60.0, aspectRatio, 0.1, 100.0
    );

    break;
  }

  case 2:
  {
    //Overhead view.
    eye = vec4(
      pos.x,
      pos.y + 20.0,
      pos.z,
      1.0
    );

    at = vec4(
      pos.x,
      pos.y + 2.0,
      pos.z,
      1.0
    );

    up = vec4(0, 0, -1, 0);

    GLfloat size = 8.0;

    camera->setOrthographic(
      -size * aspectRatio,
      size * aspectRatio,
      -size,
      size,
      0.1,
      100.0
    );

    break;
  }
  
  case 3:
  {
    //First-person view, positions camera at character's eye level
    eye = vec4(
      pos.x,
      pos.y + 3.5,  //Character 4 units tall, eye level ~3.5 units
      pos.z,
      1.0
    );
    //Direction the character is facing, obtained from updateCamera (from forward vector)
    at = vec4(
      eye.x + forward.x,
      eye.y + forward.y,
      eye.z + forward.z,
      1
    );

    up = vec4(0, 1, 0, 0);  //Set the camera's upward direction (y is up)

    camera->setPerspective( //Perspective projection for first-person view set (same as 3rd person)
      60.0, aspectRatio, 0.1, 100.0
    );

    break;
  }

  case 4:
  {
    // Selfie view, looking towards the character with background in view
    eye = vec4(
        pos.x + forward.x * 8.0,
        pos.y + 4.0,
        pos.z + forward.z * 8.0,
        1.0
    );

    // Look towards the centre of the character.
    at = vec4(
        pos.x,
        pos.y + 2.0,
        pos.z,
        1.0
    );

    up = vec4(0, 1, 0, 0);

    camera->setPerspective(
        60.0, aspectRatio, 0.1, 100.0
    );

    break;
  }

  default:
      return;
  }

  camera->setView(eye, at, up);
}

void display()
{
  glClear(GL_COLOR_BUFFER_BIT |
    GL_DEPTH_BUFFER_BIT);

  updateCamera();

  camera->sendToShader();

  const vec3 noNormal(0, 0, 0);
  glUniform3fv(normalVecLoc, 1, noNormal);

  for (int i = 0; i < 3; i++)
  {
    //Character not drawn in first-person pov
    if (cameraMode == 3 && i == 0){
      continue;
    }

    character[i]->draw();
  }

  world->draw();

  glUniform3fv(normalVecLoc, 1, noNormal);
  building->draw(cameraMode != 2);

  glutSwapBuffers();
}

bool canMoveTo(int self, vec4 newPos) //Checks if the character will collide w environement
{
  GLfloat r = character[self]->getRadius();

  if (!world->contains(newPos, r))
    return false;

  if (building->collides(newPos, r, character[self]->getHeight()))
    return false;

  //Circle-vs-circle against every other character.
  for (int i = 0; i < NUM_CHARACTERS; i++)
  {
    if (i == self)
      continue;

    vec4 other = character[i]->getPosition();
    GLfloat dx = newPos.x - other.x;
    GLfloat dz = newPos.z - other.z;
    GLfloat minDist = r + character[i]->getRadius();

    if (dx * dx + dz * dz < minDist * minDist)
      return false;
  }

  return true;
}

bool tryMove(int self, vec4 delta) 
{
  vec4 pos = character[self]->getPosition();

  vec4 steps[3] =
  {
    vec4(delta.x, 0, delta.z, 0),  //full step
    vec4(delta.x, 0, 0,       0),  //slide along X
    vec4(0,       0, delta.z, 0)   //slide along Z
  };

  for (int i = 0; i < 3; i++)
  {
    if (steps[i].x == 0 && steps[i].z == 0)
      continue;

    if (canMoveTo(self, pos + steps[i]))
    {
      character[self]->moveCharacter(steps[i]);
      return true;
    }
  }

  return false;
}

//Responsible for NPC walking path movement
void movementNPC(int self, const vec4 path[], int& waypoint){
  vec4 pos = character[self]->getPosition();  //npc's current position
  vec4 target = path[waypoint]; //get destination of npc
  vec4 direction = target - pos;
  GLfloat distance = sqrt(direction.x * direction.x + direction.z * direction.z);

  //Checks if NPC has reached its current waypoint
  if (distance < 0.01f){  //Gets within 0.01 units of destination before moving to next waypoint
    waypoint = (waypoint + 1) % NUM_WAYPOINTS; //advance waypoint number
    return;
  }

  direction = direction / distance; //normalize direction vector
  vec4 forward = character[self]->getForward(); //forward direction of npc
  GLfloat currentAngle = atan2(-forward.x, -forward.z) / DegreesToRadians;
  GLfloat targetAngle = atan2(-direction.x, -direction.z) / DegreesToRadians; //Npc angle towards waypoint
  GLfloat angleDifference = targetAngle - currentAngle;
  
  character[self]->turnCharacter(0, angleDifference, 0);

  const GLfloat moveSpeed = 0.1f; //npc walking speed
  GLfloat step = moveSpeed;
  if (distance < moveSpeed) { //prevent overshooting
    step = distance;
  }

  vec4 delta = direction * step; //npc movement vector

  if (canMoveTo(self, pos + delta)) {   //Move npc if no collision
    character[self]->moveCharacter(delta);
  }

  const GLfloat swingAmplitude = 30.0f;   //Constant max swing angles for NPCs' arms and legs (in degrees)
  const GLfloat animationSpeed = 30.0f;   //The amount of walking animation phase advances per timer update (in degrees)

  //If NPC movement was successful animate movement
  if (canMoveTo(self, pos + delta)) {
    npcWalkPhase[self] += animationSpeed; //Advance walking animation phase
    if (npcWalkPhase[self] >= 360.0f) { //Keep animation within 360 deg
      npcWalkPhase[self] -= 360.0f;
    }
    //Calculate current swing angle of arms/legs (converting degrees to radians for sin())
    GLfloat swing = swingAmplitude * sin(npcWalkPhase[self] * DegreesToRadians);
    //Arms/legs rotated in different directions (for natural walking)
    character[self]->setJointAngles(0, swing, -swing, -swing, swing);
  } else {
    //Reset walking animation if NPC movement is blocked
    npcWalkPhase[self] = 0.0f;
    //Return all NPC joints position to default (standing position)
    character[self]->setJointAngles(0, 0, 0, 0, 0);
  }

}

//----------------------------------------------------------------------------
void keyboard(unsigned char key, int x, int y)
{
  switch (key)
  {
    case 033: //Escape Key
      exit(EXIT_SUCCESS);
      break;
    case 's': //Move sun
      world->moveSun();
      break;
  }
}

void arrow(int key, int x, int y)
{
  switch (key)
  {
    case GLUT_KEY_UP:
      movingForward = true;
      break;

    case GLUT_KEY_DOWN:
      movingBackward = true;
      break;

    case GLUT_KEY_LEFT:
      turningLeft = true;
      break;

    case GLUT_KEY_RIGHT:
      turningRight = true;
      break;
    case GLUT_KEY_F1:
      cameraMode = 1;
      glutPostRedisplay();
      break;

    case GLUT_KEY_F2: 
      cameraMode = 2;
      glutPostRedisplay();
      break;

    case GLUT_KEY_F3: //Switch first-person view
      cameraMode = 3;
      glutPostRedisplay();
      break;

    case GLUT_KEY_F4: // Selfie view
      cameraMode = 4;
      glutPostRedisplay();
      break;
  }
}

void arrowRelease(int key, int x, int y)
{
  switch (key)
  {
    case GLUT_KEY_UP:
      movingForward = false;
      break;

    case GLUT_KEY_DOWN:
      movingBackward = false;
      break;

    case GLUT_KEY_LEFT:
      turningLeft = false;
      break;

    case GLUT_KEY_RIGHT:
      turningRight = false;
      break;
  }
}

void timer2(int index)
{
  index = (index + 1) % 8;  //Cycle through 8 dif day/night time (sky color and sun brightness change)
  skyColor = skyColors[index];  //Change sky color
  glClearColor(skyColor.x, skyColor.y, skyColor.z, skyColor.w);
  GLint curProgram = 0;
  glGetIntegerv(GL_CURRENT_PROGRAM, &curProgram);
  world->setLighting(static_cast<GLuint>(curProgram), sunSpecDif[index], sunAmb[index]);  //Update sun light
  glutPostRedisplay();
  glutTimerFunc(5000, timer2, index);
}

void timer(int val)
{
  const GLfloat moveSpeed = 0.08;
  const GLfloat turnSpeed = 2.0;
  const GLfloat swingAmplitude = 30.0;
  const GLfloat animationSpeed = 8.0;

  //Character rotation
  if (turningLeft)
    character[0]->turnCharacter(0, turnSpeed, 0);
  if (turningRight)
    character[0]->turnCharacter(0, -turnSpeed, 0);

  //Determine movement direction.
  int direction = 0;
  if (movingForward)
    direction += 1;
  if (movingBackward)
      direction -= 1;

  //if (direction != 0)
  //{
   //vec4 delta = character[0]->getForward()
    // * (moveSpeed * direction);

   //character[0]->moveCharacter(delta);

   if (direction != 0 && tryMove(0, character[0]->getForward() * (moveSpeed * direction)))
  {
    walkPhase += animationSpeed * direction;

    if (walkPhase >= 360.0)
        walkPhase -= 360.0;

    if (walkPhase < 0.0)
        walkPhase += 360.0;

    GLfloat swing = swingAmplitude * sin(walkPhase * DegreesToRadians);
    character[0]->setJointAngles(0, swing, -swing, -swing, swing);
  } else {
    walkPhase = 0.0;
    character[0]->setJointAngles(0, 0, 0, 0, 0);
  }

  //Update NPCs animation/movement
  movementNPC(1, npc1Path, npc1Waypoint); //NPC 1
  movementNPC(2, npc2Path, npc2Waypoint); //NPC 2

  glutPostRedisplay();

  glutTimerFunc(16, timer, 0);
}

void reshape(int width, int height) //Call when window resized, update view
{
  if (width == 0)
    width = 1;

  if (height == 0)
    height = 1;

  glViewport(0, 0, width, height);

  aspectRatio = GLfloat(width) / GLfloat(height);

  glutPostRedisplay();
}

//----------------------------------------------------------------------------

int main( int argc, char **argv )
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
  glutInitWindowSize(800, 800);

  // If you are using freeglut, the next two lines will check if 
  // the code is truly 3.2. Otherwise, comment them out
    
  glutInitContextVersion(3, 2);
  glutInitContextProfile(GLUT_CORE_PROFILE);

  glutCreateWindow("Minecraft Game");

  glewInit();

  init();

  glutDisplayFunc(display);
  glutKeyboardFunc(keyboard);
  glutSpecialFunc(arrow);
  glutSpecialUpFunc(arrowRelease);

  glutReshapeFunc(reshape);

  glutTimerFunc(16, timer, 0);
  glutTimerFunc(5000, timer2, 0);

  glutMainLoop();
  

  for (int i = 0; i < 3; i++){
    delete character[i];
  }
  delete camera;
  delete world;
  delete building;
  return 0;
}
