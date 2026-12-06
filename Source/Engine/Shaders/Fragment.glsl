#version 330 core

uniform vec3 PartColor;

out vec3 Color;

void main() {
  Color = vec3(PartColor);
}
