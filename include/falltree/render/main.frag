#version 460 core

out vec4 fragColor;

uniform sampler2D tex;
in vec2 uv;

void main() {
    fragColor = texture(tex, uv);
}