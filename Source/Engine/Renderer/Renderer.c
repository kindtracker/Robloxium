#include "Renderer.h"
#include "Camera.h"
#include "Constants.h"
#include "Engine.h"
#include "Input.h"
#include "Mesh.h"
#include "Robloxium.h"
#include "Shader.h"
#include "Texture.h"
#include "glad/gl.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include <cglm/cglm.h>

static ShaderType *ProgramShader;
static TextureType *StudTexture;
static mat4 View;
static mat4 Projection;

static int EngineRenderInstance(SDL_GLContext *GlContext,
                                InstanceType *Instance) {
  InstanceType *ChildInstance = Instance->Children;

  while (ChildInstance) {
    EngineRenderInstance(GlContext, ChildInstance);
    ChildInstance = ChildInstance->Next;
  }

  if (strcmp(Instance->ClassName, "Part") == 0) {
    float X = Instance->Position.X;
    float Y = Instance->Position.Y;
    float Z = Instance->Position.Z;

    float HalfX = Instance->Size.X / 2.0f;
    float HalfY = Instance->Size.Y / 2.0f;
    float HalfZ = Instance->Size.Z / 2.0f;

    float RepeatX = Instance->Size.X / 2.0f;
    float RepeatY = Instance->Size.Y / 2.0f;
    float RepeatZ = Instance->Size.Z / 2.0f;

    float Vertices[] = {
        // Front (+Z)
        X - HalfX, Y - HalfY, Z + HalfZ, 0, 0, X + HalfX, Y - HalfY, Z + HalfZ,
        RepeatX, 0, X + HalfX, Y + HalfY, Z + HalfZ, RepeatX, RepeatY,
        X - HalfX, Y + HalfY, Z + HalfZ, 0, RepeatY,

        // Back (-Z)
        X + HalfX, Y - HalfY, Z - HalfZ, 0, 0, X - HalfX, Y - HalfY, Z - HalfZ,
        RepeatX, 0, X - HalfX, Y + HalfY, Z - HalfZ, RepeatX, RepeatY,
        X + HalfX, Y + HalfY, Z - HalfZ, 0, RepeatY,

        // Left (-X)
        X - HalfX, Y - HalfY, Z - HalfZ, 0, 0, X - HalfX, Y - HalfY, Z + HalfZ,
        RepeatZ, 0, X - HalfX, Y + HalfY, Z + HalfZ, RepeatZ, RepeatY,
        X - HalfX, Y + HalfY, Z - HalfZ, 0, RepeatY,

        // Right (+X)
        X + HalfX, Y - HalfY, Z + HalfZ, 0, 0, X + HalfX, Y - HalfY, Z - HalfZ,
        RepeatZ, 0, X + HalfX, Y + HalfY, Z - HalfZ, RepeatZ, RepeatY,
        X + HalfX, Y + HalfY, Z + HalfZ, 0, RepeatY,

        // Top (+Y)
        X - HalfX, Y + HalfY, Z + HalfZ, 0, 0, X + HalfX, Y + HalfY, Z + HalfZ,
        RepeatX, 0, X + HalfX, Y + HalfY, Z - HalfZ, RepeatX, RepeatZ,
        X - HalfX, Y + HalfY, Z - HalfZ, 0, RepeatZ,

        // Bottom (-Y)
        X - HalfX, Y - HalfY, Z - HalfZ, 0, 0, X + HalfX, Y - HalfY, Z - HalfZ,
        RepeatX, 0, X + HalfX, Y - HalfY, Z + HalfZ, RepeatX, RepeatZ,
        X - HalfX, Y - HalfY, Z + HalfZ, 0, RepeatZ};

    uint32_t Triangles[] = {0,  1,  2,  2,  3,  0,  4,  5,  6,  6,  7,  4,
                            8,  9,  10, 10, 11, 8,  12, 13, 14, 14, 15, 12,
                            16, 17, 18, 18, 19, 16, 20, 21, 22, 22, 23, 20};

    MeshType *Mesh =
        EngineCreateMesh(Vertices, 24, Triangles, 12, &Instance->Color);

    EngineRenderMesh(Mesh, ProgramShader, StudTexture, View, Projection);
    free(Mesh);
  }

  return RobloxiumOk;
}

int EngineRender(SDL_GLContext *GlContext, InstanceType *RobloxiumRoot) {
  EngineRenderInstance(GlContext, RobloxiumRoot);

  return RobloxiumOk;
}

int EngineRendererInitialize(SDL_Window *Window, SDL_GLContext *GlContext) {
  (void)Window;
  (void)GlContext;

  ProgramShader = EngineCompileShaders(VertexShaderFileLocation,
                                       FragmentShaderFileLocation);

  StudTexture = EngineLoadTexture("Resources/Stud.png");
  if (!StudTexture) {
    LogFatal("Failed to load texture: %s", "Resources/Stud.png");
  }

  glUseProgram(ProgramShader->Id);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, StudTexture->Id);

  glUniform1i(glGetUniformLocation(ProgramShader->Id, "StudTexture"), 0);

  return RobloxiumOk;
}

static int EngineCalculateProjection(int Width, int Height) {
  float Yaw = CameraOrientation.X;
  float Pitch = CameraOrientation.Y;

  float DirectionX = cosf(Pitch) * cosf(Yaw);
  float DirectionY = sinf(Pitch);
  float DirectionZ = cosf(Pitch) * sinf(Yaw);

  vec3 CameraTarget = {CameraPosition.X + DirectionX,
                       CameraPosition.Y + DirectionY,
                       CameraPosition.Z + DirectionZ};

  vec3 CameraUp = {0.0f, 1.0f, 0.0f};

  glm_lookat((vec3){CameraPosition.X, CameraPosition.Y, CameraPosition.Z},
             CameraTarget, CameraUp, View);

  glm_perspective(glm_rad(FieldOfView),  // Field of view
                  (float)Width / Height, // Aspect ratio
                  0.1f,                  // Near plane
                  1024,                  // Far plane
                  Projection);

  return RobloxiumOk;
}

int EngineRunMainLoop(SDL_Window *Window, SDL_GLContext *GlContext,
                      InstanceType *RootInstance) {
  LogTrace("Entering main loop");

  bool Running = true;

  double LastTime = 0;
  SDL_Event Event;
  int Width = 0;
  int Height = 0;

  while (Running) {
    while (SDL_PollEvent(&Event)) {
      if (Event.type == SDL_QUIT) {
        Running = false;
      }

      EngieneInputCallback(&Event);
    }

    SDL_GetWindowSize(Window, &Width, &Height);
    glViewport(0, 0, Width, Height);

    glClearColor(SkyColorRed, SkyColorGreen, SkyColorBlue, 1);
    glClear(GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);

    double CurrentTime = SDL_GetPerformanceCounter();
    double Frequency = SDL_GetPerformanceFrequency();
    float DeltaTime = (float)((CurrentTime - LastTime) / Frequency);

    LastTime = CurrentTime;

    EngineCalculateProjection(Width, Height);

    EngineInputUpdate(Window, DeltaTime);
    EngineRender(GlContext, RootInstance);

    SDL_GL_SwapWindow(Window);
  }

  return RobloxiumOk;
}
