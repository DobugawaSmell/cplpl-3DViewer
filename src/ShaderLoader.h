#ifndef SHADER_LOADER_H
#define SHADER_LOADER_H

#include <string>
#include <GL/glew.h>

class ShaderLoader {
public:
    static GLuint createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath);
    static GLuint createShaderProgramFromSource(const std::string& vertexSource, const std::string& fragmentSource);
    
private:
    static std::string loadShaderSource(const std::string& filepath);
    static GLuint compileShader(GLenum type, const std::string& source);
    static void checkShaderErrors(GLuint shader);
    static void checkProgramErrors(GLuint program);
};

#endif
