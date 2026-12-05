#include "character.h"
#include "stb_image.h"

//Initialize the reusable cube geometry and character state.
Character::Character(GLuint vertexLoc, GLuint faceLoc, GLuint modelLoc, GLint texCoordLoc, 
                     GLint useTextureLoc, const char* skinFile,  vec4 pos, GLfloat theta_x,
                     GLfloat theta_y, GLfloat theta_z, GLfloat scale_x, GLfloat scale_y,
                     GLfloat scale_z)
    : vertex_loc(vertexLoc), face_loc(faceLoc), model_loc(modelLoc),
      use_texture_loc(useTextureLoc), tex_coord_loc(texCoordLoc), position(pos),
      rotation(theta_x, theta_y, theta_z), scale(scale_x, scale_y, scale_z),
      headAngle(0), leftArmAngle(0), rightArmAngle(0), leftLegAngle(0),
      rightLegAngle(0), color_index(0)
{
    const vec4 point[8] = { //Unit cube, centered at origin
        vec4(-0.5, -0.5, -0.5, 1.0),
        vec4( 0.5, -0.5, -0.5, 1.0),
        vec4( 0.5, -0.5,  0.5, 1.0),
        vec4(-0.5, -0.5,  0.5, 1.0),

        vec4(-0.5,  0.5, -0.5, 1.0),
        vec4( 0.5,  0.5, -0.5, 1.0),
        vec4( 0.5,  0.5,  0.5, 1.0),
        vec4(-0.5,  0.5,  0.5, 1.0)
    };

    const GLuint face[6][4] = {
        {0, 1, 2, 3},  //Bottom
        {7, 6, 5, 4},  //Top
        {0, 4, 5, 1},  //Front (-Z)
        {3, 2, 6, 7},  //Back  (+Z)
        {1, 5, 6, 2},  //Right (+X)
        {0, 3, 7, 4}   //Left  (-X)
    };

    vec4 cubeVertices[24]; //4 vertexes for each face
    for (int i = 0; i < 6; i++) {   //Gen 24 verts using existing cube geometry
        for (int j = 0; j < 4; j++) {
            cubeVertices[i * 4 + j] = point[face[i][j]];
        }
    }

    vec2 headTexCoords[24] = {  //Pixel unit coords for head texture
        //Bottom
        vec2(24, 8), vec2(16, 8),
        vec2(16, 0), vec2(24, 0),
        //Top
        vec2(16, 0), vec2(8, 0),
        vec2(8, 8), vec2(16, 8),
        //Front (-Z)
        vec2(16, 16), vec2(16, 8),
        vec2(8, 8), vec2(8, 16),
        //Back (+Z)
        vec2(24, 16), vec2(32, 16),
        vec2(32, 8), vec2(24, 8),
        //Right (+X)
        vec2(8, 16), vec2(8, 8),
        vec2(0, 8), vec2(0, 16),
        //Left (-X)
        vec2(16, 16), vec2(24, 16),
        vec2(24, 8), vec2(16, 8)    
    };
    for (int i = 0; i < 24; i++) {  //Pixel coordinates converted into normalized texture coordinates
        headTexCoords[i].x /= 64.0f;
        headTexCoords[i].y /= 64.0f;
    }

    vec2 torsoTexCoords[24] = {  //Pixel unit coords for torso texture
        //Bottom
        vec2(36, 20), vec2(28, 20),
        vec2(28, 16), vec2(36, 16),
        //Top
        vec2(28, 16), vec2(20, 16),
        vec2(20, 20), vec2(28, 20),
        //Front (-Z)
        vec2(28, 32), vec2(28, 20),
        vec2(20, 20), vec2(20, 32),
        //Back (+Z)
        vec2(32, 32), vec2(40, 32),
        vec2(40, 20), vec2(32, 20),
        //Right (+X)
        vec2(20, 32), vec2(20, 20),
        vec2(16, 20), vec2(16, 32),
        //Left (-X)
        vec2(28, 32), vec2(32, 32),
        vec2(32, 20), vec2(28, 20)
    };
    for (int i = 0; i < 24; i++) {  //Pixel coordinates converted into normalized texture coordinates
        torsoTexCoords[i].x /= 64.0f;
        torsoTexCoords[i].y /= 64.0f;
    }

    vec2 leftArmTexCoords[24] = {   //Pixel unit coords for left arm texture
        //Bottom
        vec2(44, 52), vec2(40, 52),
        vec2(40, 48), vec2(44, 48),
        //Top
        vec2(40, 48), vec2(36, 48),
        vec2(36, 52), vec2(40, 52),
        //Front (-Z)
        vec2(40, 64), vec2(40, 52),
        vec2(36, 52), vec2(36, 64),
        //Back (+Z)
        vec2(44, 64), vec2(48, 64),
        vec2(48, 52), vec2(44, 52),
        //Right (+X)
        vec2(36, 64), vec2(36, 52),
        vec2(32, 52), vec2(32, 64),
        //Left (-X)
        vec2(40, 64), vec2(44, 64),
        vec2(44, 52), vec2(40, 52)
    };
    vec2 rightArmTexCoords[24] = {  //Pixel unit coords for right arm texture
        //Bottom
        vec2(52, 20), vec2(48, 20),
        vec2(48, 16), vec2(52, 16),
        //Top
        vec2(48, 16), vec2(44, 16),
        vec2(44, 20), vec2(48, 20),
        //Front (-Z)
        vec2(48, 32), vec2(48, 20),
        vec2(44, 20), vec2(44, 32),
        //Back (+Z)
        vec2(52, 32), vec2(56, 32),
        vec2(56, 20), vec2(52, 20),
        //Right (+X)
        vec2(44, 32), vec2(44, 20),
        vec2(40, 20), vec2(40, 32),
        //Left (-X)
        vec2(48, 32), vec2(52, 32),
        vec2(52, 20), vec2(48, 20)
    };
    for (int i = 0; i < 24; i++) {  //Pixel coordinates converted into normalized texture coordinates
        leftArmTexCoords[i].x /= 64.0f;
        leftArmTexCoords[i].y /= 64.0f;

        rightArmTexCoords[i].x /= 64.0f;
        rightArmTexCoords[i].y /= 64.0f;
    }

    vec2 leftLegTexCoords[24] = {   //Pixel unit coords for left leg texture
        //Bottom
        vec2(28, 52), vec2(24, 52),
        vec2(24, 48), vec2(28, 48),

        //Top
        vec2(24, 48), vec2(20, 48),
        vec2(20, 52), vec2(24, 52),

        //Front (-Z)
        vec2(24, 64), vec2(24, 52),
        vec2(20, 52), vec2(20, 64),

        //Back (+Z)
        vec2(28, 64), vec2(32, 64),
        vec2(32, 52), vec2(28, 52),

        //Right (+X)
        vec2(20, 64), vec2(20, 52),
        vec2(16, 52), vec2(16, 64),

        //Left (-X)
        vec2(24, 64), vec2(28, 64),
        vec2(28, 52), vec2(24, 52)
    };
    vec2 rightLegTexCoords[24] = {  //Pixel unit coords for right leg texture
        //Bottom
        vec2(12, 20), vec2(8, 20),
        vec2(8, 16), vec2(12, 16),
        //Top
        vec2(8, 16), vec2(4, 16),
        vec2(4, 20), vec2(8, 20),
        //Front (-Z)
        vec2(8, 32), vec2(8, 20),
        vec2(4, 20), vec2(4, 32),
        //Back (+Z)
        vec2(12, 32), vec2(16, 32),
        vec2(16, 20), vec2(12, 20),
        //Right (+X)
        vec2(4, 32), vec2(4, 20),
        vec2(0, 20), vec2(0, 32),
        //Left (-X)
        vec2(8, 32), vec2(12, 32),
        vec2(12, 20), vec2(8, 20)
    };
    for (int i = 0; i < 24; i++) {  //Pixel coordinates converted into normalized texture coordinates
        leftLegTexCoords[i].x /= 64.0f;
        leftLegTexCoords[i].y /= 64.0f;

        rightLegTexCoords[i].x /= 64.0f;
        rightLegTexCoords[i].y /= 64.0f;
    }

    glGenVertexArrays(1, &vao); //Create vao and buffer for the character
    glGenBuffers(1, &buffer);
    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);

    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(vertex_loc);
    glVertexAttribPointer(vertex_loc, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

    glGenBuffers(6, texCoordBuffers);   //Generates texture coordinate buffers for the six body parts
    glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffers[0]);  //Bind head texture coordinate buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(headTexCoords), headTexCoords, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffers[1]);  //Bind torso texture coordinate buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(torsoTexCoords), torsoTexCoords, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffers[2]);  //Bind left arm texture coordinate buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(leftArmTexCoords), leftArmTexCoords, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffers[3]);  //Bind right arm texture coordinate buffer    
    glBufferData(GL_ARRAY_BUFFER, sizeof(rightArmTexCoords), rightArmTexCoords, GL_STATIC_DRAW);
    
    glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffers[4]);  //Bind left leg's texture coordinate buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(leftLegTexCoords), leftLegTexCoords, GL_STATIC_DRAW);

    glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffers[5]);  //Bind right leg's texture coordinate buffer
    glBufferData(GL_ARRAY_BUFFER, sizeof(rightLegTexCoords), rightLegTexCoords, GL_STATIC_DRAW);

    /*
    //Create an element buffer for each face.
    glGenBuffers(6, ebo);

    for (int i = 0; i < 6; i++)
    {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);

        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                     sizeof(face[i]),
                     face[i],
                     GL_STATIC_DRAW);
    }
    */

    int width, height, channels;    //Story img property values
    unsigned char* image = stbi_load(skinFile, &width, &height, &channels, 4);
    if (image == nullptr) { //Check if load successful
        std::cerr << "Skin loading failed: " << skinFile << std::endl;
        exit(EXIT_FAILURE);
    }

    //Generate/bind skin texture
    glGenTextures(1, &skinTexture);
    glBindTexture(GL_TEXTURE_2D, skinTexture);

    //Prevents repetition of texture
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    //Use point sampling to keep minecraft look/feel
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, image);

    stbi_image_free(image);
    glBindTexture(GL_TEXTURE_2D, 0);    //Unbind texture

    glBindVertexArray(0);
}

Character::~Character()
{
    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &buffer);
    //glDeleteBuffers(6, ebo);
    glDeleteTextures(1, &skinTexture); //Delete character skin texture from GPU memory
    glDeleteBuffers(6, texCoordBuffers);
}

void Character::next_colour()   //Change characters temp torso color
{
    color_index = (color_index + 1) % 3;
}

void Character::moveCharacter(vec4 delta)   //Moves character in world coords
{
    position.x += delta.x;
    position.y += delta.y;
    position.z += delta.z;
}

void Character::turnCharacter(GLfloat dtheta_x, GLfloat dtheta_y, GLfloat dtheta_z) //In degrees
{
    rotation.x += dtheta_x;
    rotation.y += dtheta_y;
    rotation.z += dtheta_z;
}

void Character::setJointAngles(GLfloat head, GLfloat leftArm, GLfloat rightArm, GLfloat leftLeg,
        GLfloat rightLeg)   //Independent joint angles in degrees
{
    headAngle = head;
    leftArmAngle = leftArm;
    rightArmAngle = rightArm;
    leftLegAngle = leftLeg;
    rightLegAngle = rightLeg;
}


//Render one cuboid using its model matrix and colour.
void Character::drawPart(const mat4& model, const vec4& colour, int texturePart) const
{
    glUniformMatrix4fv(model_loc, 1, GL_TRUE, model);
    glBindVertexArray(vao);

    if (texturePart >= 0) {     //Enable texture mapping when texture specified
        glUniform1i(use_texture_loc, GL_TRUE);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, skinTexture);  //Bind skin texture
        glBindBuffer(GL_ARRAY_BUFFER, texCoordBuffers[texturePart]);    //Bind body parts tex coord buffer

        glEnableVertexAttribArray(tex_coord_loc);
        glVertexAttribPointer(tex_coord_loc, 2, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));
    } else {
        //Solid colours used instead of texture mapping
        glUniform1i(use_texture_loc, GL_FALSE);
    }

    const GLfloat shade[6] = {  //Temp face shading to distinguish surfaces
        0.55, 1.0, 0.90, 0.80, 0.70, 0.75
    };

    for (int i = 0; i < 6; i++) {
        vec4 faceColour(colour.x * shade[i], colour.y * shade[i],
            colour.z * shade[i], colour.w);

        glUniform4fv(face_loc, 1, faceColour);
        
        /*
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo[i]);

        glDrawElements(GL_TRIANGLE_FAN,
                       4,
                       GL_UNSIGNED_INT,
                       nullptr);
        */
       
        glDrawArrays(GL_TRIANGLE_FAN, i * 4, 4);

    }

    //Disable texture mapping after body part drawn
    glUniform1i(use_texture_loc, GL_FALSE);

    glDisableVertexAttribArray(tex_coord_loc);

    glBindTexture(GL_TEXTURE_2D, 0);

}

void Character::draw() const    //Render complete character
{
    const vec4 skinColour(0.82, 0.65, 0.48, 1.0);
    const vec4 legColour(0.20, 0.25, 0.65, 1.0);

    const vec4 torsoColours[3] = {
        vec4(0.05, 0.65, 0.70, 1.0),
        vec4(0.25, 0.65, 0.20, 1.0),
        vec4(0.75, 0.20, 0.20, 1.0)
    };

    //Place and orient the complete character.
    mat4 root = Translate(position) * RotateX(rotation.x) * RotateY(rotation.y)
            * RotateZ(rotation.z) * Scale(scale.x, scale.y, scale.z);
    
    mat4 torsoFrame = root * Translate(0, 1.5, 0); //Hip height ~1.5 units, torso starts there
    mat4 torso = torsoFrame * Translate(0, 0.75, 0) * Scale(1.0, 1.5, 0.5);
    drawPart(torso, torsoColours[color_index], 1);
    
    mat4 head = torsoFrame * Translate(0, 1.5, 0) * RotateY(headAngle)
        * Translate(0, 0.5, 0) * Scale(1.0, 1.0, 1.0);
    drawPart(head, skinColour, 0);
    
    mat4 leftArm = torsoFrame * Translate(-0.75, 1.5, 0) * RotateX(leftArmAngle)
        * Translate(0, -0.75, 0) * Scale(0.48, 1.5, 0.5);
    drawPart(leftArm, skinColour, 2);

    mat4 rightArm = torsoFrame * Translate(0.75, 1.5, 0) * RotateX(rightArmAngle)
        * Translate(0, -0.75, 0) * Scale(0.48, 1.5, 0.5);
    drawPart(rightArm, skinColour, 3);
    
    mat4 leftLeg = torsoFrame * Translate(-0.25, 0, 0) * RotateX(leftLegAngle)
        * Translate(0, -0.75, 0) * Scale(0.48, 1.5, 0.5);
    drawPart(leftLeg, legColour, 4);
    
    mat4 rightLeg = torsoFrame * Translate(0.25, 0, 0) * RotateX(rightLegAngle)
        * Translate(0, -0.75, 0) * Scale(0.48, 1.5, 0.5);
    drawPart(rightLeg, legColour, 5);
}

vec4 Character::getForward() const 
{
    vec4 forward(0, 0, -1, 0);
    return RotateY(rotation.y) * forward;
}

vec4 Character::getPosition() const
{
  return position;
}

GLfloat Character::getRadius() const
{
  return 1.0f * scale.x;
}

GLfloat Character::getHeight() const
{
  return 4.0f * scale.y;
}