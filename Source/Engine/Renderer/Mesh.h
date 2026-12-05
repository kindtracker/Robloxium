#pragma once
#include "Shader.h"
#include "glad/gl.h"

typedef struct {
  GLuint Vao;
  GLuint Vbo;
  GLuint Ebo;
  GLsizei Vco;
} MeshType;

MeshType *EngineCreateMesh(float *Vertices, uint32_t VertexCount,
                           uint32_t *Triangles, uint32_t TriangleCount);
int EngineRenderMesh(ShaderType *ProgramShader, MeshType *Mesh);
