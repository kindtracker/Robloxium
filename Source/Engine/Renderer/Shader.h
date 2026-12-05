#pragma once

enum { VertexShaderType, FragmentShaderType };

typedef struct {
  const char *Name;
  int Kind;
  GLuint Id;
  ShaderType *Next;
} ShaderType;

ShaderType *LoadShader(const char *VertexShaderFile,
                       const char *FragmentShaderFile);
