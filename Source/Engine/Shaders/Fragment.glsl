#version 330 core

in vec2 Uv;
out vec4 FragColor;

uniform vec3 PartColor;
uniform sampler2D StudTexture;

void main() {
  if (Uv.x < 0.0 || Uv.y < 0.0) {
    FragColor = vec4(PartColor, 1.0);
    return;
  }

  vec4 TextureValue = texture(StudTexture, Uv);

  vec3 Rgb = mix(
      PartColor,
      PartColor * TextureValue.rgb,
      TextureValue.a
  );

  FragColor = vec4(Rgb, 1.0);
}
