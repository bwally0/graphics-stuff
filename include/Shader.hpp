#pragma once
#include <string>

class Shader {
public:
    unsigned int id = 0;

    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();

    void use() const;

private:
    std::string readFileToString(const char* filePath) const;

    unsigned int compileShader(const char* source, unsigned int type);
    void checkLinkErrors() const;
};