#pragma once
#include <stdint.h>

typedef struct {
  float X;
  float Y;
} Vector2Type;

typedef struct {
  float X;
  float Y;
  float Z;
} Vector3Type;

typedef struct {
  float R;
  float G;
  float B;
} Color3Type;

typedef struct InstanceType InstanceType;
struct InstanceType {
  // Ownership: Instance
  const char *ClassName; // String
  const char *Name;      // String
  uint64_t UniqueId;     // Number (uint64_t)
  Vector3Type Position;  // Vector3
  Vector3Type Size;      // Vector3
  Color3Type Color;      // Color3
  bool Anchored;         // Boolean
  bool CanCollide;       // Boolean

  InstanceType *Children; // Instance Ownership: Children
  InstanceType *Next;     // Instance Ownership: Next instance
  InstanceType *Parent;   // Instance Ownership: Parent
};

InstanceType *EngineCreateInstance(const char *ClassName, InstanceType *Parent);
int EngineDestroyInstance(InstanceType *Instance);
