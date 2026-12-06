#include "Mesh.h"
#include "Camera.h"
#include "Robloxium.h"
#include "Shader.h"
#include "Texture.h"
#include "glad/gl.h"
#include <cglm/cglm.h>

MeshType *EngineCreateMesh(float *Vertices, uint32_t VertexCount,
                           uint32_t *Triangles, uint32_t TriangleCount,
                           Color3Type *Color) {
  MeshType *Mesh = Malloc(sizeof(*Mesh));

  glGenVertexArrays(1, &Mesh->Vao);
  glBindVertexArray(Mesh->Vao);

  glGenBuffers(1, &Mesh->Vbo);
  glBindBuffer(GL_ARRAY_BUFFER, Mesh->Vbo);
  glBufferData(GL_ARRAY_BUFFER, VertexCount * 5 * sizeof(float), Vertices,
               GL_STATIC_DRAW);

  glGenBuffers(1, &Mesh->Ebo);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, Mesh->Ebo);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, TriangleCount * 3 * sizeof(uint32_t),
               Triangles, GL_STATIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float),
                        (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  Mesh->Vco = TriangleCount * 3;

  Mesh->Color[0] = Color->R;
  Mesh->Color[1] = Color->G;
  Mesh->Color[2] = Color->B;

  return Mesh;
}

int EngineRenderMesh(MeshType *Mesh, ShaderType *ProgramShader,
                     TextureType *Texture, mat4 View, mat4 Projection) {
  glUseProgram(ProgramShader->Id);

  GLint ViewLocation = glGetUniformLocation(ProgramShader->Id, "View");
  GLint ProjectionLocation =
      glGetUniformLocation(ProgramShader->Id, "Projection");

  glUniformMatrix4fv(ViewLocation, 1, GL_FALSE, (float *)View);
  glUniformMatrix4fv(ProjectionLocation, 1, GL_FALSE, (float *)Projection);

  GLint PartColorLocation =
      glGetUniformLocation(ProgramShader->Id, "PartColor");

  glUniform3fv(PartColorLocation, 1, Mesh->Color);

  glBindVertexArray(Mesh->Vao);

  glActiveTexture(GL_TEXTURE0);
  glBindTexture(GL_TEXTURE_2D, Texture->Id);

  glEnable(GL_CULL_FACE);

  glDrawElements(GL_TRIANGLES, Mesh->Vco, GL_UNSIGNED_INT, 0);

  glBindVertexArray(0);

  return RobloxiumOk;
}
