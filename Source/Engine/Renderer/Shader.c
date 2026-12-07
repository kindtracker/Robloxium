#include "Shader.h"
#include "File.h"
#include "Logger.h"
#include "Robloxium.h"
#include "glad/gl.h"

static const char FallbackVertexShader[] = {
#embed "../Shaders/Vertex.glsl"
    , 0};

static const char FallbackFragmentShader[] = {
#embed "../Shaders/Fragment.glsl"
    , 0};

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
    bool UsingFallback = false;

    if (!Content) {
      LogWarn("Using fallback shader for: %s (%s)", Shader->Name, Type);

      Content = Shader->Kind == VertexShaderType ? FallbackVertexShader
                                                 : FallbackFragmentShader;
      UsingFallback = true;
    }

    Shader->Id =
        glCreateShader(Shader->Kind == VertexShaderType ? GL_VERTEX_SHADER
                                                        : GL_FRAGMENT_SHADER);
    glShaderSource(Shader->Id, 1, &Content, NULL);
    glCompileShader(Shader->Id);

    if (!UsingFallback) {
      free(Content);
    }

    glGetShaderiv(Shader->Id, GL_COMPILE_STATUS, &Status);

    if (!Status) {
      glGetShaderiv(Shader->Id, GL_INFO_LOG_LENGTH, &InfoLogLength);
      char *ErrorMessage = Malloc(InfoLogLength + 1);

      glGetShaderInfoLog(Shader->Id, InfoLogLength, NULL, ErrorMessage);
      LogWarn("Failed to compile shader: %s (%s):\n%s\b", Shader->Name, Type,
              ErrorMessage);
      free(ErrorMessage);

      UsingFallback = true;

      LogWarn("Using fallback shader");
      Content = Shader->Kind == VertexShaderType ? FallbackVertexShader
                                                 : FallbackFragmentShader;

      glShaderSource(Shader->Id, 1, &Content, NULL);
      glCompileShader(Shader->Id);

      glGetShaderiv(Shader->Id, GL_COMPILE_STATUS, &Status);

      if (!Status) {
        LogFatal("Failed to compile fallback shader: %s (%s)", Shader->Name,
                 Type);
      }
    }

    glAttachShader(ProgramShader->Id, Shader->Id);

    Shader = Shader->Next;
  }

  LogInfo("Linking shaders into progarm");
  glLinkProgram(ProgramShader->Id);

  if (!Status) {
    glGetProgramiv(ProgramShader->Id, GL_INFO_LOG_LENGTH, &InfoLogLength);
    char *ErrorMessage = Malloc(InfoLogLength + 1);
    glGetProgramInfoLog(ProgramShader->Id, InfoLogLength, NULL, ErrorMessage);

    LogFatal("Failed to link program:\n%s\b", ErrorMessage);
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
