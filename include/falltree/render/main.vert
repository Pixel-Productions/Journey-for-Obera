#version 460 core

struct transform2 {
    vec2 pos, scale, offset;
    float rot;
};

layout (location = 0) in vec2 apos;
layout (location = 1) in vec2 auv;

out vec2 uv;

uniform transform2 transform;

void main() {
    uv = auv;
    
    vec2 vpos;

    vpos.x = cos(apos.x + transform.pos.x) * transform.scale.x;
    vpos.y = sin(apos.y + transform.pos.y) * transform.scale.y;

    gl_Position = vec4(vpos, 0, 1);
}