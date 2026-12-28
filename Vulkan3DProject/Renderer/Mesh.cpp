#define TINYOBJLOADER_IMPLEMENTATION
#include <tiny_obj_loader.h>
#include "Mesh.hpp"


//--------------LOADING MODELS
//void Mesh::loadModel(const std::string& modelPath)
//{
//    tinyobj::attrib_t                attrib;
//    std::vector<tinyobj::shape_t>    shapes;
//    std::vector<tinyobj::material_t> materials;
//    std::string                      warn, err;
//
//    if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, modelPath.c_str()))
//    {
//        throw std::runtime_error(warn + err);
//    }
//
//    for (const auto& shape : shapes)
//    {
//        for (const auto& index : shape.mesh.indices)
//        {
//            Vertex vertex{};
//
//            vertex.pos = {
//                attrib.vertices[3 * index.vertex_index + 0],
//                attrib.vertices[3 * index.vertex_index + 1],
//                attrib.vertices[3 * index.vertex_index + 2]
//            };
//
//            vertex.texCoord = {
//                attrib.texcoords[2 * index.texcoord_index + 0],
//                1.0f - attrib.texcoords[2 * index.texcoord_index + 1]
//            };
//
//            vertex.color = { 1.0f, 1.0f, 1.0f };
//
//            vertices.push_back(vertex);
//            indices.push_back(indices.size());
//        }
//    }
//}

void Mesh::loadModel(const std::string& modelPath, const std::string& mtlDir, const std::string& texturesDir, VulkanContext& vkContext, SwapChain& appSwapChain) {
    tinyobj::attrib_t attrib;
    std::vector<tinyobj::shape_t> shapes;
    std::vector<tinyobj::material_t> materials;
    std::string warn, err;

    // 4-м параметром передаём &materials, а 6-м — папку с .mtl файлом!
    if (!tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, modelPath.c_str(), mtlDir.c_str())) {
        throw std::runtime_error(warn + err);
    }

    // 1. Загружаем все текстуры из материалов .mtl
    textures.clear();
    if (materials.empty()) {
        std::filesystem::path modelFsPath(modelPath);
        std::string stem = modelFsPath.stem().string(); // например, "viking_room"

        // Проверяем возможные пути к текстуре с тем же именем
        std::vector<std::string> candidates = {
            mtlDir + stem + ".png",
            mtlDir + stem + ".jpg",
            texturesDir + stem + ".png",
            texturesDir + stem + ".jpg"
        };

        std::string foundTexture;
        for (const auto& candidate : candidates) {
            if (std::filesystem::exists(candidate)) {
                foundTexture = candidate;
                break;
            }
        }

        Texture defaultTex;
        if (!foundTexture.empty()) {
            defaultTex.createTextureImage(vkContext, foundTexture);
        }
        else {
            defaultTex.createDefaultTexture(vkContext, appSwapChain);
        }
        defaultTex.createTextureImageView(vkContext, appSwapChain);
        defaultTex.createTextureSampler(vkContext);
        textures.push_back(std::move(defaultTex));

    }
    else {
        for (const auto& mat : materials) {
            textures.emplace_back();
            if (!mat.diffuse_texname.empty()) {
                std::string texPath = mtlDir + mat.diffuse_texname;
                if (!std::filesystem::exists(texPath)) {
                    texPath = texturesDir + mat.diffuse_texname;
                }
                // Заменяем обратные слэши Windows на прямые при необходимости
                for (char& c : texPath) if (c == '\\') c = '/';
                textures.back().createTextureImage(vkContext, texPath);
                textures.back().createTextureImageView(vkContext, appSwapChain);
                textures.back().createTextureSampler(vkContext);
            }
            else {
                textures.back().createDefaultTexture(vkContext, appSwapChain);
                textures.back().createTextureImageView(vkContext, appSwapChain);
                textures.back().createTextureSampler(vkContext);
            }
        }
    }

    // 2. Группируем индексы треугольников по ID материала
    std::unordered_map<Vertex, uint32_t> uniqueVertices{};
    std::unordered_map<int, std::vector<uint32_t>> indicesByMaterial;

    for (const auto& shape : shapes) {
        size_t indexOffset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); f++) {
            int fv = shape.mesh.num_face_vertices[f];
            int matId = shape.mesh.material_ids.empty() ? 0 : shape.mesh.material_ids[f];
            if (matId < 0) matId = 0;

            for (int v = 0; v < fv; v++) {
                tinyobj::index_t idx = shape.mesh.indices[indexOffset + v];

                Vertex vertex{};
                vertex.pos = {
                    attrib.vertices[3 * idx.vertex_index + 0],
                    attrib.vertices[3 * idx.vertex_index + 1],
                    attrib.vertices[3 * idx.vertex_index + 2]
                };

                if (idx.texcoord_index >= 0) {
                    vertex.texCoord = {
                        attrib.texcoords[2 * idx.texcoord_index + 0],
                        1.0f - attrib.texcoords[2 * idx.texcoord_index + 1]
                    };
                }

                vertex.color = { 1.0f, 1.0f, 1.0f };

                if (uniqueVertices.count(vertex) == 0) {
                    uniqueVertices[vertex] = static_cast<uint32_t>(vertices.size());
                    vertices.push_back(vertex);
                }
                indicesByMaterial[matId].push_back(uniqueVertices[vertex]);
            }
            indexOffset += fv;
        }
    }

    // 3. Собираем единый массив indices и заполняем границы subMeshes
    indices.clear();
    subMeshes.clear();
    for (auto& [matId, matIndices] : indicesByMaterial) {
        SubMesh sub{};
        sub.materialId = matId;
        sub.indexOffset = static_cast<uint32_t>(indices.size());
        sub.indexCount = static_cast<uint32_t>(matIndices.size());

        indices.insert(indices.end(), matIndices.begin(), matIndices.end());
        subMeshes.push_back(sub);
    }
}


//--------------VERTEX BUFFER CREATION
void Mesh::createVertexBuffer(VulkanContext& vkContext)
{
    vk::DeviceSize bufferSize = sizeof(vertices[0]) * vertices.size();

    auto [stagingBuffer, stagingBufferMemory] =
        vkContext.createBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

    void* dataStaging = stagingBufferMemory.mapMemory(0, bufferSize);
    memcpy(dataStaging, vertices.data(), bufferSize);
    stagingBufferMemory.unmapMemory();

    std::tie(vertexBuffer, vertexBufferMemory) =
        vkContext.createBuffer(bufferSize, vk::BufferUsageFlagBits::eVertexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal);

    vkContext.copyBuffer(stagingBuffer, vertexBuffer, bufferSize);

}

//------------------INDEX BUFFER
void Mesh::createIndexBuffer(VulkanContext& vkContext)
{
    vk::DeviceSize bufferSize = sizeof(indices[0]) * indices.size();

    auto [stagingBuffer, stagingBufferMemory] =
        vkContext.createBuffer(bufferSize, vk::BufferUsageFlagBits::eTransferSrc, vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent);

    void* data = stagingBufferMemory.mapMemory(0, bufferSize);
    memcpy(data, indices.data(), (size_t)bufferSize);
    stagingBufferMemory.unmapMemory();

    std::tie(indexBuffer, indexBufferMemory) =
        vkContext.createBuffer(bufferSize, vk::BufferUsageFlagBits::eIndexBuffer | vk::BufferUsageFlagBits::eTransferDst, vk::MemoryPropertyFlagBits::eDeviceLocal);

    vkContext.copyBuffer(stagingBuffer, indexBuffer, bufferSize);
}