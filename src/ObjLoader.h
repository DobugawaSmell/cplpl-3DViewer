#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <tiny_obj_loader.h>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

struct Mesh {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    std::string name;
};

class ObjLoader {
public:
    static bool loadObj(const std::string& filepath, std::vector<Mesh>& meshes);
    static void createBuffers(const Mesh& mesh, unsigned int& VAO, unsigned int& VBO, unsigned int& EBO);
    static void cleanupBuffers(unsigned int VAO, unsigned int VBO, unsigned int EBO);

private:
    static void processMesh(const tinyobj::mesh_t& mesh, const std::vector<tinyobj::real_t>& vertices,
                           const std::vector<tinyobj::real_t>& normals, const std::vector<tinyobj::real_t>& texcoords,
                           Mesh& outputMesh);
};

#endif
