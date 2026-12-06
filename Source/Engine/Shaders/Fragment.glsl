#version 330 core

in vec2 Uv;
out vec4 FragColor;

uniform vec3 PartColor;
uniform sampler2D StudTexture;

void main() {
  vec4 TextureValue = texture(StudTexture, Uv);
  vec3 RGB = mix(vec3(PartColor), PartColor * TextureValue.rgb,
                TextureValue.a);

  FragColor = vec4(RGB, 1.0);
}
