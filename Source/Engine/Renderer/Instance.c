#include "Instance.h"
#include "Mesh.h"
#include "Renderer.h"
#include "Robloxium.h"

int EngineRenderInstance(InstanceType *Instance, RenderStateType *State) {
  InstanceType *ChildInstance = Instance->Children;

  while (ChildInstance) {
    EngineRenderInstance(ChildInstance, State);
    ChildInstance = ChildInstance->Next;
  }

  if (strcmp(Instance->ClassName, "Part") == 0) {
    float X = Instance->Position.X;
    float Y = Instance->Position.Y;
    float Z = Instance->Position.Z;

    float HalfX = Instance->Size.X / 4.0f;
    float HalfY = Instance->Size.Y / 4.0f;
    float HalfZ = Instance->Size.Z / 4.0f;

    float RepeatX = Instance->Size.X / 4.0f;
    float RepeatY = Instance->Size.Y / 4.0f;
    float RepeatZ = Instance->Size.Z / 4.0f;

    (void)RepeatY;

    float Vertices[] = {
        // Front (+Z)
        X - HalfX, Y - HalfY, Z + HalfZ, -1, -1, X + HalfX, Y - HalfY,
        Z + HalfZ, RepeatX, 0, X + HalfX, Y + HalfY, Z + HalfZ, -1, -1,
        X - HalfX, Y + HalfY, Z + HalfZ, -1, -1,

        // Back (-Z)
        X + HalfX, Y - HalfY, Z - HalfZ, -1, -1, X - HalfX, Y - HalfY,
        Z - HalfZ, RepeatX, 0, X - HalfX, Y + HalfY, Z - HalfZ, -1, -1,
        X + HalfX, Y + HalfY, Z - HalfZ, -1, -1,

        // Left (-X)
        X - HalfX, Y - HalfY, Z - HalfZ, -1, -1, X - HalfX, Y - HalfY,
        Z + HalfZ, RepeatZ, 0, X - HalfX, Y + HalfY, Z + HalfZ, -1, -1,
        X - HalfX, Y + HalfY, Z - HalfZ, -1, -1,

        // Right (+X)
        X + HalfX, Y - HalfY, Z + HalfZ, -1, -1, X + HalfX, Y - HalfY,
        Z - HalfZ, RepeatZ, 0, X + HalfX, Y + HalfY, Z - HalfZ, -1, -1,
        X + HalfX, Y + HalfY, Z + HalfZ, -1, -1,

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

    EngineRenderMesh(Mesh, State->ProgramShader, State->StudTexture,
                     State->View, State->Projection);
    free(Mesh);
  }

  return RobloxiumOk;
}
