#include "Mesh.h"
#include "Camera.h"
#include "Robloxium.h"
#include "Shader.h"
#include "glad/gl.h"
#include <cglm/cglm.h>

MeshType *EngineCreateMesh(float *Vertices, uint32_t VertexCount,
                           uint32_t *Triangles, uint32_t TriangleCount) {
  MeshType *Mesh = Malloc(sizeof(*Mesh));

  glGenVertexArrays(1, &Mesh->Vao);
  glBindVertexArray(Mesh->Vao);

  glGenBuffers(1, &Mesh->Vbo);
  glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
  glBufferData(GL_ARRAY_BUFFER, VertexCount * 3 * sizeof(float), Vertices,
               GL_STATIC_DRAW);

  glGenBuffers(1, &Mesh->Ebo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Mesh->Ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, TriangleCount * 3 * sizeof(uint32_t),
               Triangles, GL_STATIC_DRAW);

  Mesh->Vco = TriangleCount * 3;

  return Mesh;
}

int EngineRenderMesh(MeshType *Mesh, ShaderType *ProgramShader, mat4 View,
                     mat4 Projection) {
  GLint ViewLocation = glGetUniformLocation(ProgramShader->Id, "uView");
  GLint ProjectionLocation =
      glGetUniformLocation(ProgramShader->Id, "uProjection");

  glUniformMatrix4fv(ViewLocation, 1, GL_FALSE, (float *)View);
  glUniformMatrix4fv(ProjectionLocation, 1, GL_FALSE, (float *)Projection);

  glUseProgram(ProgramShader->Id);
  glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

  glBindVertexArray(Mesh->Vao);

  glEnableVertexAttribArray(0);
  glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);

  glDrawElements(GL_TRIANGLES, Mesh->Vco, GL_UNSIGNED_INT, 0);

  glDisableVertexAttribArray(0);
  glBindVertexArray(0);

  return RobloxiumOk;
}
