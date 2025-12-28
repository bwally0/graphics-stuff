#include "Mesh.hpp"

#include <iostream>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

using namespace std;

Mesh::Mesh(float* vertices, unsigned int numVertices, unsigned int* indices, unsigned int numIndices) : numVertices(numVertices), numIndices(numIndices) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    usingEBO = (indices != nullptr && numIndices > 0);
    if (usingEBO) {
        glGenBuffers(1, &EBO);
    }

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, numVertices * 3 * sizeof(float), vertices, GL_STATIC_DRAW);
    
    if (usingEBO) {
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, numIndices * sizeof(unsigned int), indices, GL_STATIC_DRAW);
    }

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindVertexArray(0); 
}

Mesh::~Mesh() {
    glDeleteBuffers(1, &VBO);
    glDeleteVertexArrays(1, &VAO);
    if (usingEBO) {
        glDeleteBuffers(1, &EBO);
    }
}

void Mesh::draw() const {
    glBindVertexArray(VAO);
    if (usingEBO) {
        glDrawElements(GL_TRIANGLES, numIndices, GL_UNSIGNED_INT, 0);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, numVertices);
    }
    glBindVertexArray(0);
}

