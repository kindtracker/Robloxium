#pragma once
#include "glad/gl.h"

typedef struct {
  GLuint Vao;
  GLuint Vbo;
  GLuint Ebo;
  GLsizei Vco;
} MeshType;

typedef struct {
  GLuint Program;
} ShaderType;

MeshType *EngineCreateMesh(float *Vertices, uint32_t VertexCount,
                           uint32_t *Triangles, uint32_t TriangleCount);
int EngineRenderMesh(MeshType *Mesh);
