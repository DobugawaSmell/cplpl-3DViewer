cmake_minimum_required(VERSION 3.10)
project(OpenGLTriangle)

# C++17指定
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# GLFWとGLEWを探す（Homebrewでインストール済み前提）
find_package(PkgConfig REQUIRED)
pkg_search_module(GLFW REQUIRED glfw3)
find_package(OpenGL REQUIRED)

# ヘッダー検索パス
include_directories(
    ${GLFW_INCLUDE_DIRS}
    /opt/homebrew/include
)

# ライブラリ検索パス
link_directories(
    ${GLFW_LIBRARY_DIRS}
    /opt/homebrew/lib
)

# 実行ファイル
add_executable(OpenGLTriangle 
    src/main.cpp
    external/tiny_obj_loader.cc
)

# リンク
target_link_libraries(OpenGLTriangle
    ${OPENGL_LIBRARIES}
    glfw
    GLEW
)