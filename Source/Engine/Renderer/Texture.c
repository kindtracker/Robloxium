#include "glad/gl.h"
#include <stdint.h>
#include <wchar.h>
#define STB_IMAGE_IMPLEMENTATION
#include "Robloxium.h"
#include "Texture.h"
#include "stb_image.h"

static TextureType *EngineCreateMissingTexture(void) {
  TextureType *Texture = Malloc(sizeof(TextureType));

  const uint8_t Pixels[] = {255, 0, 255, 255, 0,   0, 0,   255,
                            0,   0, 0,   255, 255, 0, 255, 255};

  Texture->Width = 2;
  Texture->Height = 2;
  Texture->Name = "MissingTexture";

  glGenTextures(1, &Texture->Id);
  glBindTexture(GL_TEXTURE_2D, Texture->Id);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 2, 2, 0, GL_RGBA, GL_UNSIGNED_BYTE,
               Pixels);

  return Texture;
}

TextureType *EngineLoadTexture(const char *Name) {
  TextureType *Texture = Malloc(sizeof(TextureType));

  int Width;
  int Height;
  int Components;

  uint8_t *Image = stbi_load(Name, &Width, &Height, &Components, 4);
  if (!Image) {
    LogWarn("Failed to load texture: %s", Name);

    TextureType *MissingTexture = EngineCreateMissingTexture();
    return MissingTexture;
  }

  glGenTextures(1, &Texture->Id);
  glBindTexture(GL_TEXTURE_2D, Texture->Id);

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
                  GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, Width, Height, 0, GL_RGBA,
               GL_UNSIGNED_BYTE, Image);

  glGenerateMipmap(GL_TEXTURE_2D);

  stbi_image_free(Image);

  return Texture;
}
