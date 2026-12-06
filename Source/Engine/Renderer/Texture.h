#pragma once
#include "glad/gl.h"

typedef struct {
  GLuint Id;
  const char *Name;
  int Width;
  int Height;
} TextureType;

TextureType *EngineLoadTexture(const char *Name);
