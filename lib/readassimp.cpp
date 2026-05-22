#include "readassimp.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <stdexcept>
#include <iostream>

void parse_assimp_file(PolyFileSink* sink, const std::string& filename)
{
    Assimp::Importer importer;

    // Load scene with triangulation and other basic optimizations
    const aiScene* scene = importer.ReadFile(filename,
        aiProcess_Triangulate |
        aiProcess_JoinIdenticalVertices |
        aiProcess_SortByPType);

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
    {
        throw std::runtime_error("Assimp Error: " + std::string(importer.GetErrorString()));
    }

    PolyFileSink::prop_list_t empty_props;

    // Iterate through all meshes in the scene
    for (unsigned int m = 0; m < scene->mNumMeshes; ++m)
    {
        aiMesh* mesh = scene->mMeshes[m];
        std::vector<PolyFileSink::vertex_id_t> vertex_map(mesh->mNumVertices);

        // Insert all vertices
        for (unsigned int v = 0; v < mesh->mNumVertices; ++v)
        {
            aiVector3D pos = mesh->mVertices[v];
            vertex_map[v] = sink->insert_vertex(pos.x, pos.y, pos.z, empty_props);
        }

        // Insert all faces
        for (unsigned int f = 0; f < mesh->mNumFaces; ++f)
        {
            aiFace face = mesh->mFaces[f];
            if (face.mNumIndices != 3) continue; // Should be handled by aiProcess_Triangulate

            PolyFileSink::vertex_id_list_t vl;
            for (unsigned int i = 0; i < face.mNumIndices; ++i)
            {
                vl.push_back(vertex_map[face.mIndices[i]]);
            }
            
            // Assign a label based on mesh index if no other info available
            PolyFileSink::prop_list_t face_props;
            face_props.object_id = "assimp_mesh_" + std::to_string(m);
            face_props.object_number = m;
            
            sink->insert_facet(vl, face_props);
        }
    }
}
