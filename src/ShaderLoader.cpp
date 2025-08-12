


#include "ShaderLoader.h"
#include <iostream>
#include <fstream>
#include <sstream>

GLuint ShaderLoader::createShaderProgram(const std::string& vertexPath, const std::string& fragmentPath) {
    std::string vertexSource = loadShaderSource(vertexPath);
    std::string fragmentSource = loadShaderSource(fragmentPath);
    
    if (vertexSource.empty() || fragmentSource.empty()) {
        return 0;
    }
    
    return createShaderProgramFromSource(vertexSource, fragmentSource);
}

GLuint ShaderLoader::createShaderProgramFromSource(const std::string& vertexSource, const std::string& fragmentSource) {
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
    
    if (vertexShader == 0 || fragmentShader == 0) {
        return 0;
    }
    
    // シェーダープログラムの作成とリンク
    GLuint program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);
    
    checkProgramErrors(program);
    
    // シェーダーはリンク後に削除可能
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    return program;
}

std::string ShaderLoader::loadShaderSource(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file) {
        std::cerr << "シェーダーファイルが開けません: " << filepath << std::endl;
        return "";
    }
    
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

GLuint ShaderLoader::compileShader(GLenum type, const std::string& source) {
    GLuint shader = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(shader, 1, &src, nullptr);
    glCompileShader(shader);
    
    checkShaderErrors(shader);
    
    return shader;
}

void ShaderLoader::checkShaderErrors(GLuint shader) {
    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "シェーダーコンパイルエラー: " << infoLog << std::endl;
    }
}

void ShaderLoader::checkProgramErrors(GLuint program) {
    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cerr << "シェーダープログラムリンクエラー: " << infoLog << std::endl;
    }
}