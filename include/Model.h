#pragma once

#include "assimp/material.h"
#include "assimp/mesh.h"
#include <vector>
#include <string>

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <Mesh.h>
#include <Texture.h>

class Model {
  public :
    Model();
    void loadModel(const std::string filePath);
    void render();
    void clear();
    ~Model();

private :
    void loadNode(aiNode *node, const aiScene *scene);
    void loadMesh(aiMesh *mesh, const aiScene *scene);
    void loadMaterial(const aiScene *scene);

    std::vector<Mesh*> meshList;
    std::vector<Texture*> textureList;
    std::vector<unsigned int> meshToTexture;
};
