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

typedef struct InstanceType InstanceType;
struct InstanceType {
  const char *ClassName; // String
  const char *Name;      // String
  uint64_t UniqueId;     // Number (uint64_t)
  Vector3Type Position;  // Vector3
  Vector3Type Size;      // Vector3
  bool Anchored;         // Boolean
  bool CanCollide;       // Boolean

  InstanceType *Children; // Instance
  InstanceType *Next;     // Instance
  InstanceType *Parent;   // Instance
};

InstanceType *EngineCreateInstance(const char *ClassName, InstanceType *Parent);
