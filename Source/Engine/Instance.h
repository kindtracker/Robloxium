#pragma once

typedef struct {
  float X;
  float Y;
  float Z;
} Vector3Type;

typedef struct InstanceType InstanceType;
struct InstanceType {
  const char *ClassName; // String
  const char *Name;      // String
  Vector3Type *Position;
  Vector3Type *Size;
};
