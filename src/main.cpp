#include <iostream>
#include <fstream>
#include <sstream>

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <Mesh.hpp>
#include <Shader.hpp>

using namespace std;


float vertices[] = {
     0.5f,  0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
    -0.5f, -0.5f, 0.0f,
    -0.5f,  0.5f, 0.0f
};
unsigned int indices[] = {
    0, 1, 3,
    1, 2, 3
};  

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
}

void glfw_error_callback(int error, const char* description) {
    cerr << "GLFW Error " << error << ": " << description << endl;
}

void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

int main() {
    glfwSetErrorCallback(glfw_error_callback);

    if (!glfwInit()) {
        cerr << "failed to initialize GLFW" << endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(800, 600, "graphics stuff", nullptr, nullptr);
    if (!window) {
        cerr << "failed to create GLFW window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGL((GLADloadfunc) glfwGetProcAddress)) {
        cerr << "failed to initialize GLAD" << endl;
        glfwTerminate();
        return -1;
    }

    glViewport(0, 0, 800, 600);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback); // register callback

    const char* vertexPath = "shaders/basic.vert";
    const char* fragmentPath = "shaders/basic.frag";

    {
        Shader basicShader(vertexPath, fragmentPath);
        Mesh squareMesh(vertices, 4, indices, 6);

        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
        //glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

        // render loop
        while (!glfwWindowShouldClose(window)) {
            processInput(window);

            // background
            glClearColor(0.4f, 0.4f, 0.4f, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT);

            // mesh
            basicShader.use();
            squareMesh.draw();

            glfwSwapBuffers(window);
            glfwPollEvents();
        }
    } // delete objects before termination

    cout << "terminating ..." << endl;
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}