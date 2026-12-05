#include "glad/gl.h"

#include "File.h"
#include "Logger.h"
#include "Robloxium.h"
#include "Shader.h"

GLuint LoadShader(const char *VertexShaderFile,
                  const char *FragmentShaderFile) {
  ShaderType *VertexShader = Malloc(sizeof(ShaderType));
  ShaderType *FragmentShader = Malloc(sizeof(FragmentType));

  const char *VertexShaderContent = Fopen(VertexShaderFile);
  const char *FragmentShaderContent = Fopen(FragmentShaderFile);

  VertexShader->Kind = VertexShaderType;
  VertexShader->Name = VertexShaderFile;
  FragmentShader->Kind = FragmentShaderType;
  FragmentShader->Name = FragmentShaderFile;
  VertexShader->Next = FragmentShader;

  ShaderType *Shader = VertexShader;
  while (Shader) {
    const char *Type = Shader->Kind == VertexShaderType ? "Vertex" : "Fragment";
    LogInfo("Compiling shader: %s (%s)", Shader->Name, Type);

    Shader->Id = glCreateShader(GL_VERTEX_SHADER);

    Shader = Shader->Next
  }
}
