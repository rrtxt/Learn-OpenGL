#pragma once

#include "GL/glew.h"
#include "GL/gl.h"
#include "GLFW/glfw3.h"

class Mesh {
    public:
        Mesh();
        void CreateMesh(GLfloat *vertices, unsigned int verticesCount, GLuint *indices, unsigned int indicesCount);
        void RenderMesh();
        void ClearMesh();
        ~Mesh();

    private:
        GLuint VBO, VAO, EBO;
        GLsizei indexCount;
};
