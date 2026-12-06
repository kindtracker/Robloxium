#include "glad/gl.h"

#include "File.h"
#include "Logger.h"
#include "Robloxium.h"
#include "Shader.h"

ShaderType *EngineCompileShaders(const char *VertexShaderFile,
                                 const char *FragmentShaderFile) {
  ShaderType *VertexShader = Malloc(sizeof(ShaderType));
  ShaderType *FragmentShader = Malloc(sizeof(ShaderType));
  ShaderType *ProgramShader = Malloc(sizeof(ShaderType));

  VertexShader->Kind = VertexShaderType;
  VertexShader->Name = VertexShaderFile;
  FragmentShader->Kind = FragmentShaderType;
  FragmentShader->Name = FragmentShaderFile;
  VertexShader->Next = FragmentShader;

  ProgramShader->Id = glCreateProgram();
  ProgramShader->Kind = ProgramShaderType;

  ShaderType *Shader = VertexShader;
  int InfoLogLength = 0;
  int Status = 0;

  while (Shader) {
    const char *Type = Shader->Kind == VertexShaderType ? "Vertex" : "Fragment";
    LogInfo("Compiling shader: %s (%s)", Shader->Name, Type);

    const char *Content = Fopen(Shader->Name);

    Shader->Id =
        glCreateShader(Shader->Kind == VertexShaderType ? GL_VERTEX_SHADER
                                                        : GL_FRAGMENT_SHADER);
    glShaderSource(Shader->Id, 1, &Content, NULL);
    glCompileShader(Shader->Id);
    free(Content);

    glGetShaderiv(Shader->Id, GL_COMPILE_STATUS, &Status);

    if (!Status) {
      char *ErrorMessage = Malloc(InfoLogLength + 1);
      glGetShaderInfoLog(Shader->Id, InfoLogLength, NULL, ErrorMessage);

      LogFatal("Failed to compile shader:\n%s", ErrorMessage);

      free(ErrorMessage);
    }

    glAttachShader(ProgramShader->Id, Shader->Id);

    Shader = Shader->Next;
  }

  LogInfo("Linking shaders into progarm");
  glLinkProgram(ProgramShader->Id);

  glGetShaderiv(ProgramShader->Id, GL_INFO_LOG_LENGTH, &Status);

  if (!Status) {
    char *ErrorMessage = Malloc(InfoLogLength + 1);
    glGetShaderInfoLog(Shader->Id, InfoLogLength, NULL, ErrorMessage);

    LogFatal("Failed to link program:\n%s", ErrorMessage);

    free(ErrorMessage);
  }

  Shader = VertexShader;

  while (Shader) {
    glDetachShader(ProgramShader->Id, Shader->Id);
    glDeleteShader(Shader->Id);

    void *NextShader = Shader->Next;
    free(Shader);
    Shader = NextShader;
  }

  return ProgramShader;
}
