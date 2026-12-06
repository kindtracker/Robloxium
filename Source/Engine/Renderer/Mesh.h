#pragma once
#include "Instance.h"
#include "Shader.h"
#include "Texture.h"
#include "glad/gl.h"
#include <cglm/cglm.h>

typedef struct {
  GLuint Vao;
  GLuint Vbo;
  GLuint Ebo;
  GLsizei Vco;
  vec3 Color;
} MeshType;

MeshType *EngineCreateMesh(float *Vertices, uint32_t VertexCount,
                           uint32_t *Triangles, uint32_t TriangleCount,
                           Color3Type *Color);
int EngineRenderMesh(MeshType *Mesh, ShaderType *ProgramShader,
                     TextureType *Texture, mat4 View, mat4 Projection);
