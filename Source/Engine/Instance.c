#include "Instance.h"
#include "BrickColor.h"
#include "Rng.h"
#include "Robloxium.h"

InstanceType *EngineCreateInstance(const char *ClassName,
                                   InstanceType *Parent) {
  InstanceType *Instance = Malloc(sizeof(InstanceType));
  Instance->ClassName = StrDup(ClassName ? ClassName : "Instance");
  Instance->Name = StrDup(ClassName ? ClassName : "Instance");
  Instance->UniqueId = Rng64();
  Instance->Position = (Vector3Type){.X = 0, .Y = 0, .Z = 0};
  Instance->Size = (Vector3Type){.X = 0, .Y = 0, .Z = 0};
  Instance->Color = *EngineBrickColorToColor3(BrickColorMediumStoneGrey);
  Instance->Anchored = true;
  Instance->CanCollide = true;
  Instance->Parent = Parent;

  return Instance;
}

int EngineDestroyInstance(InstanceType *Instance) {
  InstanceType *ChildInstance = Instance->Children;

  while (ChildInstance) {
    InstanceType *NextInstance = ChildInstance->Next;
    EngineDestroyInstance(ChildInstance);
    ChildInstance = NextInstance;
  }

  free(Instance->ClassName);
  free(Instance->Name);

  free(Instance);

  return RobloxiumOk;
}
