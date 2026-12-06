#version 330 core

layout (location = 0) in vec3 Position;
layout (location = 1) in vec2 TextureCoordinates;

out vec2 Uv;

uniform mat4 View;
uniform mat4 Projection;

void main() {
  Uv = TextureCoordinates;
  gl_Position = Projection * View * vec4(Position, 1.0);
}
