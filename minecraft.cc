#include <Angel.h>
#include <iostream>

#include "camera.h"
#include "character.h"
#include "world.h"

using namespace std;

//----------------------------------------------------------------------------

Character *character[2];
Camera *camera;
World *world;

vec4 skyColor[2] =  //use this with timer for day and night cycle?
    { vec4(0.52, 0.8, 1.0, 1.0),
      vec4(0.01,0.01,0.46,1)
    };

vec4 mainPos(0, 0, 0, 0);

void init()
{
  GLint faceColourLoc, modelLoc, viewLoc, projLoc;

  // Load shaders and use the resulting shader program
  GLuint program = InitShader("vshader.glsl", "fshader.glsl");
  glUseProgram(program);
  faceColourLoc = glGetUniformLocation(program, "uFaceColour");
  modelLoc = glGetUniformLocation(program, "uModel");
  viewLoc = glGetUniformLocation(program, "uView");
  projLoc = glGetUniformLocation(program, "uProjection");

  // Initialize the vertex position attribute from the vertex shader
  GLuint loc = glGetAttribLocation( program, "vPosition" );

  character[0] = new Character(loc, faceColourLoc, modelLoc, mainPos);
  character[1] = new Character(loc, faceColourLoc, modelLoc, vec4(3, 0, 0, 0),
		       0, 0, 45, 1, 1, 2);

  vec4 eye(0, -4, 3, 1);
  vec4 at(0, 0, 2, 1);
  vec4 up(0,0,1,0);
  camera = new Camera(viewLoc, projLoc, eye, at, up, -10, 10, -3, 15, -1, 100);

  world = new World(loc, faceColourLoc, modelLoc, vec4(0, 0, 0, 0));

  
  glClearColor(0.52, 0.8, 1.0, 1.0); // blue background

  glEnable(GL_DEPTH_TEST);
  glClearDepth(1.0);
  glDepthFunc(GL_LESS);
}

//----------------------------------------------------------------------------

void display( void )
{
  glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

  camera->sendToShader();
  for (int i = 0; i < 2; i++) {
    character[i]->draw();
  }
  world->draw();

  glutSwapBuffers();
}

//----------------------------------------------------------------------------

void
keyboard( unsigned char key, int x, int y )
{
  switch ( key ) {
  case 033:
    exit( EXIT_SUCCESS );
    break;
  case 'a':
    camera->moveCam(0.2, 0.0, 0.0);
    break;
  case 'd':
    camera->moveCam(-0.2, 0.0, 0.0);
    break;
  case 's':
    camera->moveCam(0.0, -0.2, 0.0);
    break;
  case 'w':
    camera->moveCam(0.0, 0.2, 0.0);
    break;
  case 'e':
    camera->turnCam(0.0, 0.5, 0.0);
    break;
  case 'r':
    camera->turnCam(0.0, -0.5, 0.0);
    break;
  case 'f':
    camera->turnCam(0.5, 0.0, 0.0);
    break;
  case 'g':
    camera->turnCam(-0.5, 0.0, 0.0);
    break;
  }
  glutPostRedisplay();
}

void arrow(int key, int x, int y)
{
  switch (key) {
  case GLUT_KEY_LEFT:
    character[0]->moveCharacter(vec4(-0.2, 0, 0, 0));
    camera->moveCam(-0.2, 0.0, 0.0);
    break;
  case GLUT_KEY_RIGHT:
    character[0]->moveCharacter(vec4(0.2, 0, 0, 0));
    camera->moveCam(0.2, 0.0, 0.0);
    break;
  case GLUT_KEY_UP:
    character[0]->moveCharacter(vec4(0, 0.2, 0.0, 0));
    camera->moveCam(0.0, 0.2, 0.0);
    break;
  case GLUT_KEY_DOWN:
    character[0]->moveCharacter(vec4(0, -0.2, 0.0, 0));
    camera->moveCam(0.0, -0.2, 0.0);
    break;
  }
  glutPostRedisplay();
}

/*void timer(int val)
{
  for (int i = 0; i < 2; i++) {
    character[i]->next_colour();
  }
  glutPostRedisplay();
  glutTimerFunc(3000, timer, 0);
}*/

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
  //glutTimerFunc(3000, timer, 0);
  
  glutMainLoop();

  for (int i = 0; i < 2; i++) {
    delete character[i];
  }
  delete camera;
  delete world;
  return 0;
}
