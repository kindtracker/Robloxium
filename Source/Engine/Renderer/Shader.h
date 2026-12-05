#pragma once

enum { VertexShaderType, FragmentShaderType, ProgramShaderType };

typedef struct ShaderType ShaderType;

struct ShaderType {
  const char *Name;
  int Kind;
  GLuint Id;
  ShaderType *Next;
};

ShaderType *LoadShader(const char *VertexShaderFile,
                       const char *FragmentShaderFile);
