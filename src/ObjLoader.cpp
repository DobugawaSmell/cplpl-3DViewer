


#include "ObjLoader.h"
#include <iostream>
#include <unordered_map>

bool ObjLoader::loadObj(const std::string& filepath, std::vector<Mesh>& meshes) {
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, filepath.c_str())) {
        std::cerr << "OBJファイルの読み込みに失敗しました: " << filepath << std::endl;
        if (!warn.empty()) std::cerr << "警告: " << warn << std::endl;
        if (!err.empty()) std::cerr << "エラー: " << err << std::endl;
        return false;
    }

    if (!warn.empty()) std::cout << "警告: " << warn << std::endl;

    meshes.clear();
    meshes.reserve(shapes.size());

    for (const auto& shape : shapes) {
        Mesh mesh;
        mesh.name = shape.name;
        processMesh(shape.mesh, attrib.vertices, attrib.normals, attrib.texcoords, mesh);
        meshes.push_back(mesh);
    }

    std::cout << "OBJファイルを正常に読み込みました: " << filepath << std::endl;
    std::cout << "メッシュ数: " << meshes.size() << std::endl;
    
    return true;
}

void ObjLoader::processMesh(const tinyobj::mesh_t& mesh, 
                           const std::vector<tinyobj::real_t>& vertices,
                           const std::vector<tinyobj::real_t>& normals, 
                           const std::vector<tinyobj::real_t>& texcoords,
                           Mesh& outputMesh) {
    
    std::unordered_map<std::string, unsigned int> vertexMap;
    std::vector<Vertex> uniqueVertices;
    
    for (size_t i = 0; i < mesh.indices.size(); i += 3) {
        // 面の頂点インデックス
        tinyobj::index_t idx0 = mesh.indices[i];
        tinyobj::index_t idx1 = mesh.indices[i + 1];
        tinyobj::index_t idx2 = mesh.indices[i + 2];

        // 3つの頂点を処理
        for (int j = 0; j < 3; j++) {
            tinyobj::index_t idx = mesh.indices[i + j];
            
            // 頂点の一意性をチェックするためのキーを作成
            std::string vertexKey = std::to_string(idx.vertex_index) + "_" + 
                                   std::to_string(idx.normal_index) + "_" + 
                                   std::to_string(idx.texcoord_index);
            
            if (vertexMap.find(vertexKey) == vertexMap.end()) {
                Vertex vertex;
                
                // 位置
                if (idx.vertex_index >= 0) {
                    vertex.position = glm::vec3(
                        vertices[3 * idx.vertex_index],
                        vertices[3 * idx.vertex_index + 1],
                        vertices[3 * idx.vertex_index + 2]
                    );
                }
                
                // 法線
                if (idx.normal_index >= 0) {
                    vertex.normal = glm::vec3(
                        normals[3 * idx.normal_index],
                        normals[3 * idx.normal_index + 1],
                        normals[3 * idx.normal_index + 2]
                    );
                } else {
                    vertex.normal = glm::vec3(0.0f, 1.0f, 0.0f); // デフォルト法線
                }
                
                // テクスチャ座標
                if (idx.texcoord_index >= 0) {
                    vertex.texCoord = glm::vec2(
                        texcoords[2 * idx.texcoord_index],
                        texcoords[2 * idx.texcoord_index + 1]
                    );
                } else {
                    vertex.texCoord = glm::vec2(0.0f, 0.0f);
                }
                
                vertexMap[vertexKey] = uniqueVertices.size();
                uniqueVertices.push_back(vertex);
            }
            
            outputMesh.indices.push_back(vertexMap[vertexKey]);
        }
    }
    
    outputMesh.vertices = uniqueVertices;
}

void ObjLoader::createBuffers(const Mesh& mesh, unsigned int& VAO, unsigned int& VBO, unsigned int& EBO) {
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    // 頂点データをVBOにコピー
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, mesh.vertices.size() * sizeof(Vertex), 
                 mesh.vertices.data(), GL_STATIC_DRAW);

    // インデックスデータをEBOにコピー
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, mesh.indices.size() * sizeof(unsigned int), 
                 mesh.indices.data(), GL_STATIC_DRAW);

    // 頂点属性の設定
    // 位置
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
    glEnableVertexAttribArray(0);
    
    // 法線
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), 
                         (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(1);
    
    // テクスチャ座標
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), 
                         (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void ObjLoader::cleanupBuffers(unsigned int VAO, unsigned int VBO, unsigned int EBO) {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}