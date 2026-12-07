#include "Renderer.h"
#include "Camera.h"
#include "Input.h"
#include "Mesh.h"
#include "Robloxium.h"
#include "glad/gl.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_video.h>
#include <cglm/cglm.h>

RenderStateType RenderState = {0};

int EngineRender(InstanceType *RobloxiumRoot) {
  EngineRenderInstance(RobloxiumRoot, &RenderState);

  return RobloxiumOk;
}

int EngineRendererInitialize(SDL_Window *Window, SDL_GLContext *GlContext) {
  (void)Window;
  (void)GlContext;

  RenderState.ProgramShader = EngineCompileShaders(VertexShaderFileLocation,
                                                   FragmentShaderFileLocation);

  RenderState.StudTexture = EngineLoadTexture("Resources/Stud.png");
  if (!RenderState.StudTexture) {
    LogFatal("Failed to load texture: %s", "Resources/Stud.png");
  }

  glUseProgram(RenderState.ProgramShader->Id);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, RenderState.StudTexture->Id);

  glUniform1i(
      glGetUniformLocation(RenderState.ProgramShader->Id, "StudTexture"), 0);

  RenderState.Window = Window;
  RenderState.GlContext = GlContext;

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
             CameraTarget, CameraUp, RenderState.View);

  glm_perspective(glm_rad(FieldOfView),  // Field of view
                  (float)Width / Height, // Aspect ratio
                  0.1f,                  // Near plane
                  1024,                  // Far plane
                  RenderState.Projection);

  return RobloxiumOk;
}

int EngineRunMainLoop(SDL_Window *Window, SDL_GLContext *GlContext,
                      InstanceType *RootInstance) {
  (void)GlContext;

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
    EngineRender(RootInstance);

    SDL_GL_SwapWindow(Window);
  }

  return RobloxiumOk;
}
