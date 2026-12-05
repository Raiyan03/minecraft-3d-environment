#version 150

in vec4 vPosition;
in vec2 vTexCoord;

// uniform means this is the same value for all vertices
uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;
uniform mat3 uNormalMatrix;
uniform vec3 uNormalVec;
uniform vec4 uLightPos;
uniform vec4 uBulbPos; 

//out vec4 vColour;
out vec3 vPosition2;
out vec3 vNormal2;
out vec3 vLightPos2;
out vec2 texCoord;
out vec3 vBulbPos2;
out vec3 vWorldPos;

void main()
{
  //gl_Position = uProjection * uView * uModel * vPosition;
  //vColour = uFaceColour;

  vec4 vPositionMV = uView * uModel * vPosition;
  gl_Position = uProjection * vPositionMV;
  vNormal2 = mat3(uView) * uNormalMatrix * uNormalVec;
  vPosition2 = vPositionMV.xyz / vPositionMV.w;
  vLightPos2 = (uView * uLightPos).xyz;
  texCoord = vTexCoord;
  vBulbPos2 = (uView * uBulbPos).xyz;
  vWorldPos = (uModel * vPosition).xyz;
}
