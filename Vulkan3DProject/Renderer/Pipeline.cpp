#include "Pipeline.hpp"


// read file
static std::vector<char> readFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error("failed to open file! " + filename);
    }

    std::vector<char> buffer(file.tellg());

    file.seekg(0, std::ios::beg);
    file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));

    file.close();

    return buffer;
}
//
[[nodiscard]] vk::raii::ShaderModule createShaderModule(VulkanContext& vkContext, const std::vector<char>& code)
{
    vk::ShaderModuleCreateInfo createInfo{
       .codeSize = code.size() * sizeof(char),
       .pCode = reinterpret_cast<const uint32_t*>(code.data())
    };
    vk::raii::ShaderModule shaderModule{ vkContext.device, createInfo };

    return shaderModule;
}

void Pipeline::createDescriptorSetLayout(VulkanContext& vkContext)
{
    std::array<vk::DescriptorSetLayoutBinding, 2> bindings{
                { {
                    .binding = 0,
                    .descriptorType = vk::DescriptorType::eUniformBuffer,
                    .descriptorCount = 1,
                    .stageFlags = vk::ShaderStageFlagBits::eVertex
                },
                {
                    .binding = 1,
                    .descriptorType = vk::DescriptorType::eCombinedImageSampler,
                    .descriptorCount = 1,
                    .stageFlags = vk::ShaderStageFlagBits::eFragment
                } }
    };

    vk::DescriptorSetLayoutCreateInfo layoutInfo{
        .bindingCount = static_cast<uint32_t>(bindings.size()),
        .pBindings = bindings.data()
    };

    descriptorSetLayout = vk::raii::DescriptorSetLayout(vkContext.device, layoutInfo);
}

//--------------GRAPHICS PIPELINE--SHADER MODULES
void Pipeline::createGraphicsPipeline(VulkanContext& vkContext, SwapChain& appSwapChain) {
    vk::raii::ShaderModule shaderModule = createShaderModule(vkContext, readFile(std::string(SHADERS_DIR) + "slang.spv"));

    vk::PipelineShaderStageCreateInfo vertShaderStageInfo{
        .stage = vk::ShaderStageFlagBits::eVertex,
        .module = shaderModule,
        .pName = "vertMain" };

    vk::PipelineShaderStageCreateInfo fragShaderStageInfo{
        .stage = vk::ShaderStageFlagBits::eFragment,
        .module = shaderModule,
        .pName = "fragMain" };

    vk::PipelineShaderStageCreateInfo shaderStages[] = {
        vertShaderStageInfo,
        fragShaderStageInfo };

    vk::PipelineLayoutCreateInfo pipelineLayoutInfo{
        .setLayoutCount = 1,
        .pSetLayouts = &*descriptorSetLayout,
        .pushConstantRangeCount = 0 };

    pipelineLayout = vk::raii::PipelineLayout(vkContext.device, pipelineLayoutInfo);

    //--------------FIXED FUNCTION---DYNAMIC STATE
    std::vector<vk::DynamicState> dynamicStates = {
        vk::DynamicState::eViewport,
        vk::DynamicState::eScissor };

    vk::PipelineDynamicStateCreateInfo dynamicState{
        .dynamicStateCount = static_cast<uint32_t>(dynamicStates.size()),
        .pDynamicStates = dynamicStates.data() };

    auto bindingDescription = Vertex::getBindingDescription();
    auto attributeDescriptions = Vertex::getAttributeDescriptions();
    vk::PipelineVertexInputStateCreateInfo vertexInputInfo{
        .vertexBindingDescriptionCount = 1,
        .pVertexBindingDescriptions = &bindingDescription,
        .vertexAttributeDescriptionCount = static_cast<uint32_t>(attributeDescriptions.size()),
        .pVertexAttributeDescriptions = attributeDescriptions.data() };

    // create triangle 
    vk::PipelineInputAssemblyStateCreateInfo inputAssembly{
        .topology = vk::PrimitiveTopology::eTriangleList };
    // in pipeline we point quatity area of view
    vk::PipelineViewportStateCreateInfo viewportState{
        .viewportCount = 1,
        .scissorCount = 1 };

    // rasteriztor take geometry created vertex and make it to fragments
    vk::PipelineRasterizationStateCreateInfo rasterizer{
        .depthClampEnable = vk::False,
        .rasterizerDiscardEnable = vk::False,
        .polygonMode = vk::PolygonMode::eFill,
        .cullMode = vk::CullModeFlagBits::eBack,
        .frontFace = vk::FrontFace::eCounterClockwise,
        .depthBiasEnable = vk::False,
        .lineWidth = 1.0f };

    vk::PipelineMultisampleStateCreateInfo multisampling{
        .rasterizationSamples = vk::SampleCountFlagBits::e1,
        .sampleShadingEnable = vk::False };
    //color mix
    vk::PipelineColorBlendAttachmentState colorBlendAttachment{
        .blendEnable = vk::False,
        .colorWriteMask = vk::ColorComponentFlagBits::eR | vk::ColorComponentFlagBits::eG | vk::ColorComponentFlagBits::eB | vk::ColorComponentFlagBits::eA };

    vk::PipelineColorBlendStateCreateInfo colorBlending{
        .logicOpEnable = vk::False,
        .logicOp = vk::LogicOp::eCopy,
        .attachmentCount = 1,
        .pAttachments = &colorBlendAttachment };

    vk::PipelineDepthStencilStateCreateInfo depthStencil{
       .depthTestEnable = vk::True,
       .depthWriteEnable = vk::True,
       .depthCompareOp = vk::CompareOp::eLess,
       .depthBoundsTestEnable = vk::False,
       .stencilTestEnable = vk::False };

    vk::Format depthFormat = appSwapChain.findDepthFormat(vkContext);
    //all these combined fully define the functionality of the graphics pipeline
    vk::StructureChain<vk::GraphicsPipelineCreateInfo, vk::PipelineRenderingCreateInfo> pipelineCreateInfoChain = {
        { .stageCount = 2,
         .pStages = shaderStages,
         .pVertexInputState = &vertexInputInfo,
         .pInputAssemblyState = &inputAssembly,
         .pViewportState = &viewportState,
         .pRasterizationState = &rasterizer,
         .pMultisampleState = &multisampling,
         .pDepthStencilState = &depthStencil,
         .pColorBlendState = &colorBlending,
         .pDynamicState = &dynamicState,
         .layout = pipelineLayout,
         .renderPass = nullptr },
        { .colorAttachmentCount = 1,
            .pColorAttachmentFormats = &appSwapChain.swapChainSurfaceFormat.format,
            .depthAttachmentFormat = depthFormat } };

    graphicsPipeline = vk::raii::Pipeline(vkContext.device, nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>());
    
    //-----Second pipeline for grid
    rasterizer.polygonMode = vk::PolygonMode::eLine;
    wireframePipeline = vk::raii::Pipeline(vkContext.device, nullptr, pipelineCreateInfoChain.get<vk::GraphicsPipelineCreateInfo>());
}