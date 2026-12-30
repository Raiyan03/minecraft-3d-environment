#version 150
in vec3 world;
uniform vec3 colour;
uniform vec3 sun;
uniform float daylight;
uniform vec2 feet[3];
out vec4 pixel;

float noiseAt(vec2 cell) {
    vec3 p = fract(cell.xyx * vec3(0.1031, 0.1030, 0.0973));
    p += dot(p, p.yzx + 33.33);
    return fract((p.x + p.y) * p.z);
}

void main() {
    vec3 normal = normalize(cross(dFdx(world), dFdy(world)));
    vec3 base = colour;
    bool inside = abs(world.x) < 5.51 && world.z < -5.49 && world.z > -16.51
               && world.y < 6.51;
    if (abs(world.y) < 0.001 && normal.y > 0.9) {
        vec2 cell = floor(world.xz * 4.0);
        if (inside || (world.z > -5.5 && abs(world.x) < 1.6 + 0.4 * noiseAt(cell)))
            base = vec3(0.87, 0.7, 0.49);
        base *= 0.86 + 0.21 * noiseAt(cell) + 0.1 * noiseAt(floor(world.xz));
        for (int i = 0; i < 3; ++i)
            base *= mix(0.53, 1.0, smoothstep(0.6, 1.25, distance(world.xz, feet[i])));
    }

    vec3 ambient = mix(vec3(0.17,0.22,0.39), vec3(0.62,0.65,0.7), daylight);
    vec3 lamp = vec3(0,5.55,-11) - world;
    if (inside) {
        ambient = vec3(0.25,0.23,0.22) + vec3(1.6,1.1,0.6)
                * max(dot(normal, normalize(lamp)), 0.0) / (1.0 + 0.04 * dot(lamp,lamp));
    } else {
        ambient += vec3(0.53,0.47,0.36) * daylight * max(dot(normal, normalize(sun)), 0.0);
    }
    if (colour.r > 0.99 && colour.g > 0.8)
        ambient = vec3(1.0);
    pixel = vec4(base * ambient, 1.0);
}
