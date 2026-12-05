#version 150

//in vec4 vColour;
in vec3 vPosition2;
in vec3 vNormal2;
in vec3 vLightPos2;
in vec2 texCoord;
in vec3 vBulbPos2;
in vec3 vWorldPos;

uniform sampler2D uTextureMap;
uniform bool uUseTexture;
uniform vec3 uLightAmbient;
uniform vec3 uLightDiffuse;
uniform vec3 uLightSpecular;
uniform vec4 uFaceColour;
uniform float uShininess;

//Building's interior light bulb
uniform vec3 uBulbLight;     
uniform vec3 uInteriorMin;  
uniform vec3 uInteriorMax;
uniform bool uUnlit;         

out vec4 fColour;

void main() {
    vec3 surfaceColor;
    if (uUseTexture) {
        surfaceColor = texture(uTextureMap, texCoord).rgb;
    } else {
        surfaceColor = uFaceColour.rgb;
    }

    if (uUnlit) {
        fColour = vec4(surfaceColor, 1.0);
        return;
    }

    vec3 N;
    if (dot(vNormal2, vNormal2) > 0.0) {
        N = normalize(vNormal2);
    } else {
        N = normalize(cross(dFdx(vPosition2), dFdy(vPosition2)));
        if (!gl_FrontFacing) {
            N = -N;
        }
    }

    vec3 L = normalize(vLightPos2 - vPosition2);
    vec3 V = normalize(-vPosition2);
    vec3 H = normalize(L+V);


    bool inside = all(greaterThanEqual(vWorldPos, uInteriorMin))
               && all(lessThanEqual(vWorldPos, uInteriorMax));
    float sun = inside ? 0.0 : 1.0;

    vec3 ambient = uLightAmbient * surfaceColor;
    vec3 diffuse = sun * uLightDiffuse * surfaceColor * max(0.0, dot(N, L));
    vec3 specular = sun * uLightSpecular * surfaceColor * pow(max(0.0, dot(N, H)), 4*uShininess);

    vec3 bulb = vec3(0.0);
    if (inside) {
        vec3 Lb = vBulbPos2 - vPosition2;
        float d = length(Lb);
        Lb = Lb / d;
        vec3 Hb = normalize(Lb + V);
        float atten = 1.0 / (1.0 + 0.02 * d * d);
        bulb = atten * uBulbLight * surfaceColor
             * (max(0.0, dot(N, Lb)) + pow(max(0.0, dot(N, Hb)), 4*uShininess));
    }

    fColour.rgb = ambient + diffuse + specular + bulb;
    fColour.a = 1.0;
}