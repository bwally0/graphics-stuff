#pragma once

class Mesh {
public:
    Mesh(float* vertices, unsigned int numVertices, unsigned int* indices = nullptr, unsigned int numIndices = 0);
    ~Mesh();
    
    void draw() const;

private:
    unsigned int VAO, VBO, EBO;
    unsigned int numVertices, numIndices;

    bool usingEBO = false;
};
