#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include "../external/tiny_obj_loader.h"
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <cmath>
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

struct Vertex {
    GLfloat position[3];
    GLfloat normal[3];
    GLfloat texcoord[2];
};

// カメラ用変数
float yaw = -90.0f;   // 左右
float pitch = 0.0f;   // 上下
float radius = 30.0f;  // カメラ距離
double lastX, lastY;
bool dragging = false;

// コールバック
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            dragging = true;
            glfwGetCursorPos(window, &lastX, &lastY);
        } else if (action == GLFW_RELEASE) {
            dragging = false;
        }
    }
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    if (dragging) {
        float sensitivity = 0.3f;
        float dx = xpos - lastX;
        float dy = ypos - lastY;

        yaw += dx * sensitivity;
        pitch -= dy * sensitivity;

        // ピッチの制限
        if (pitch > 89.0f) pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        lastX = xpos;
        lastY = ypos;
    }
}

glm::mat4 getViewMatrix() {
    float camX = radius * cos(glm::radians(pitch)) * cos(glm::radians(yaw));
    float camY = radius * sin(glm::radians(pitch));
    float camZ = radius * cos(glm::radians(pitch)) * sin(glm::radians(yaw));

    glm::vec3 cameraPos = glm::vec3(camX, camY, camZ);
    return glm::lookAt(cameraPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
}

bool loadOBJ(const std::string& filename, std::vector<Vertex>& vertices) {
    tinyobj::ObjReaderConfig reader_config;
    tinyobj::ObjReader reader;

    if (!reader.ParseFromFile(filename, reader_config)) {
        if (!reader.Error().empty()) {
            std::cerr << "TinyObjReader error: " << reader.Error() << std::endl;
        }
        return false;
    }

    if (!reader.Warning().empty()) {
        std::cout << "TinyObjReader warning: " << reader.Warning() << std::endl;
    }

    auto& attrib = reader.GetAttrib();
    auto& shapes = reader.GetShapes();

    for (const auto& shape : shapes) {
        size_t index_offset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++) {
            size_t fv = shape.mesh.num_face_vertices[f];

            for (size_t v = 0; v < fv; v++) {
                tinyobj::index_t idx = shape.mesh.indices[index_offset + v];

                Vertex vert = {};

                // 頂点座標
                vert.position[0] = attrib.vertices[3 * idx.vertex_index + 0];
                vert.position[1] = attrib.vertices[3 * idx.vertex_index + 1];
                vert.position[2] = attrib.vertices[3 * idx.vertex_index + 2];

                // 法線
                if (idx.normal_index >= 0) {
                    vert.normal[0] = attrib.normals[3 * idx.normal_index + 0];
                    vert.normal[1] = attrib.normals[3 * idx.normal_index + 1];
                    vert.normal[2] = attrib.normals[3 * idx.normal_index + 2];
                }

                // UV座標
                if (idx.texcoord_index >= 0) {
                    vert.texcoord[0] = attrib.texcoords[2 * idx.texcoord_index + 0];
                    vert.texcoord[1] = attrib.texcoords[2 * idx.texcoord_index + 1];
                }

                vertices.push_back(vert);
            }
            index_offset += fv;
        }
    }

    return true;
}

std::string loadShaderSource(const char* filepath) {
    std::ifstream file(filepath);
    if (!file) {
        std::cerr << "シェーダーファイルが開けません: " << filepath << std::endl;
        return "";
    }
    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

int main() {
    if (!glfwInit()) {
        std::cerr << "GLFW 初期化失敗" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE); // macOS対応

    GLFWwindow* window = glfwCreateWindow(800, 800, "OpenGL Triangle", nullptr, nullptr);
    if (!window) {
        std::cerr << "ウィンドウ作成失敗" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "GLEW 初期化失敗" << std::endl;
        return -1;
    }

    std::vector<Vertex> vertices;

    std::string fileName;
    std::cout << "OBJファイル名を入力してください (例: model/Neptune.obj): ";
    std::getline(std::cin, fileName);

    if( fileName.empty() ) {
        std::cout << "ファイル名が入力されていません" << std::endl;
    }
    if (!loadOBJ(fileName, vertices)) {  // cube.obj → Neptune.obj
        std::cerr << "Failed to load OBJ file" << std::endl;
        return -1;
    }

    // 頂点データ（3つの頂点で三角形）
    // float vertices[] = {
    //      0.0f,  0.5f, 0.0f,  // 上
    //     -0.5f, -0.5f, 0.0f,  // 左下
    //      0.5f, -0.5f, 0.0f   // 右下
    // };

    // 頂点バッファオブジェクト(VBO)と頂点配列オブジェクト(VAO)の作成
    GLuint VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // VAOをバインドして状態を保存
    glBindVertexArray(VAO);

    // VBOに頂点データをコピー
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

    std::cout << "Loaded " << vertices.size() << " vertices." << std::endl;

    // 頂点属性の設定を修正
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    // シェーダーをコンパイルする関数
    auto compileShader = [](GLenum type, const char* source) -> GLuint {
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        int success;
        char infoLog[512];
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
            glGetShaderInfoLog(shader, 512, nullptr, infoLog);
            std::cerr << "シェーダーコンパイルエラー: " << infoLog << std::endl;
            return 0;
        }
        return shader;
    };

    std::string vertexShaderSource = loadShaderSource("shader/shader.vert");
    std::string fragmentShaderSource = loadShaderSource("shader/shader.frag");

    // 頂点シェーダーコンパイル
    GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexShaderSource.c_str());
    if (vertexShader == 0) return -1;

    // フラグメントシェーダーコンパイル
    GLuint fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource.c_str());
    if (fragmentShader == 0) return -1;

    // シェーダープログラムの作成とリンク
    GLuint shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // リンクの成功確認
    int success;
    char infoLog[512];
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, nullptr, infoLog);
        std::cerr << "シェーダープログラムリンクエラー: " << infoLog << std::endl;
        return -1;
    }

    // シェーダーはリンク後に削除可能
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
    
    // マウスのボタンとカーソル位置のコールバックを設定
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);

    // デプステストを有効化
    glEnable(GL_DEPTH_TEST);

    // メインループ
    while (!glfwWindowShouldClose(window)) {
        float time = glfwGetTime();
        // 背景色を指定してバッファをクリア
        glClearColor(0.9f, 0.9f, 0.9f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);  // デプスバッファもクリア

        // シェーダー使用
        glUseProgram(shaderProgram);

        // カメラ設定
        // model 行列を回転させる
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::rotate(model, time * glm::radians(50.0f), glm::vec3(0.5f, 1.0f, 0.0f));

        glm::mat4 view = getViewMatrix();
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.f/600.f, 0.1f, 1000.0f);

        GLuint modelLoc = glGetUniformLocation(shaderProgram, "model");
        GLuint viewLoc = glGetUniformLocation(shaderProgram, "view");
        GLuint projectionLoc = glGetUniformLocation(shaderProgram, "projection");

        glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
        glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));
        // VAOをバインドして描画
        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, vertices.size());

        // バッファ入れ替えとイベント処理
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // 後処理
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}