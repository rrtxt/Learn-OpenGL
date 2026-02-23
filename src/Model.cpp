#include "Model.h"
#include "Mesh.h"
#include "Texture.h"
#include "assimp/material.h"
#include "assimp/mesh.h"
#include "assimp/postprocess.h"
#include "assimp/scene.h"
#include "assimp/types.h"
#include <cstdio>

Model::Model(){

}

void Model::render(){
    for (size_t i = 0; i < meshList.size(); i++){
        unsigned int materialIdx = meshToTexture[i];
        if (materialIdx < textureList.size() && textureList[materialIdx]){
            textureList[materialIdx]->useTexture();
        }

        meshList[i]->RenderMesh();
    }
}

void Model::loadModel(const std::string filePath){
    printf("Load model : %s\n", filePath.c_str());
    Assimp::Importer importer;
    const aiScene *scene = importer.ReadFile(filePath.c_str(), aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals);

    if (!scene){
        printf("Model %s failed to load: %s\n", filePath.c_str(), importer.GetErrorString());
        return;
    }

    loadNode(scene->mRootNode, scene);
    printf("Finished load node : %s\n", filePath.c_str());

    loadMaterial(scene);
    printf("Finished load model : %s\n", filePath.c_str());
}

void Model::loadNode(aiNode *node, const aiScene *scene){
    printf("Load mesh...\n");
    for (size_t i = 0; i < node->mNumMeshes; i++){
        loadMesh(scene->mMeshes[node->mMeshes[i]], scene);
    }

    printf("Load node...\n");
    for (size_t i = 0; i < node->mNumChildren; i++){
        loadNode(node->mChildren[i], scene);
    }
}

void Model::loadMesh(aiMesh *mesh, const aiScene *scene){
   std::vector<GLfloat> vertices;
   std::vector<unsigned int> indices;

   for (size_t i = 0; i < mesh->mNumVertices; i++){
       vertices.insert(vertices.end(), {mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z});
       if (mesh->mTextureCoords[0]){
           vertices.insert(vertices.end(), {mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y});
       } else {
           vertices.insert(vertices.end(), {0.0f, 0.0f});
       }
       vertices.insert(vertices.end(), {mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z});
   }

   for (size_t i = 0; i < mesh->mNumFaces; i++){
       aiFace face = mesh->mFaces[i];
       for (size_t j = 0; j < face.mNumIndices; j++){
           indices.push_back(face.mIndices[j]);
       }
   }

   Mesh* newMesh = new Mesh();
   newMesh->CreateMesh(&vertices[0], vertices.size(), &indices[0], indices.size());
   meshList.push_back(newMesh);
   meshToTexture.push_back(mesh->mMaterialIndex);
}

void Model::loadMaterial(const aiScene *scene){
    textureList.resize(scene->mNumMaterials);

    for (size_t i = 0; i < scene->mNumMaterials; i++){
        aiMaterial* material = scene->mMaterials[i];

        textureList[i] = nullptr;

        if(material->GetTextureCount(aiTextureType_DIFFUSE)){
            aiString path;
            if (material->GetTexture(aiTextureType_DIFFUSE, 0, &path) == AI_SUCCESS){
                int idx = std::string(path.data).rfind("\\");
                std::string filename = std::string(path.data).substr(idx+1);

                std::string texturePath = std::string("./assets/textures/") + filename;

                textureList[i] = new Texture(texturePath.c_str());

                printf("Loading texture: %s\n", texturePath.c_str());

                if (!textureList[i]->loadTextureA()){
                    printf("Failed to load texture : %s\n", texturePath.c_str());
                    delete textureList[i];
                    textureList[i] = nullptr;
                }
            }
        }

        if (!textureList[i]){
            textureList[i] = new Texture("./assets/textures/plain.png");
            textureList[i]->loadTexture();
        }
    }
}

void Model::clear(){
    for (size_t i = 0; i < meshList.size(); i++){
        if (meshList[i]){
            delete meshList[i];
            meshList[i] = nullptr;
        }
    }

    for (size_t i = 0; i < textureList.size(); i++){
        if (textureList[i]){
            delete textureList[i];
            textureList[i] = nullptr;
        }
    }
}

Model::~Model(){
    clear();
}
