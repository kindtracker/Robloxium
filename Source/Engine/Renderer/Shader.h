#pragma once
#include "glad/gl.h"

enum { VertexShaderType, FragmentShaderType, ProgramShaderType };

typedef struct ShaderType ShaderType;

struct ShaderType {
  const char *Name;
  int Kind;
  GLuint Id;
  ShaderType *Next;
};

ShaderType *EngineCompileShaders(const char *VertexShaderFile,
                                 const char *FragmentShaderFile);
