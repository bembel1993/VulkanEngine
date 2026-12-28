#include "Buffer.hpp"


void Buffer::createCommandBuffers(VulkanContext& vkContext) {
    commandBuffers.clear();
    vk::CommandBufferAllocateInfo allocInfo{
        .commandPool = vkContext.commandPool,
        .level = vk::CommandBufferLevel::ePrimary,
        .commandBufferCount = MAX_FRAMES_IN_FLIGHT
    };
    commandBuffers = vk::raii::CommandBuffers(vkContext.device, allocInfo);
}

void Buffer::createUniformBuffers(VulkanContext& vkContext) {
    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        vk::DeviceSize bufferSize = sizeof(UniformBufferObject);
        auto [buffer, bufferMem] = vkContext.createBuffer(
            bufferSize,
            vk::BufferUsageFlagBits::eUniformBuffer,
            vk::MemoryPropertyFlagBits::eHostVisible | vk::MemoryPropertyFlagBits::eHostCoherent
        );
        uniformBuffers.emplace_back(std::move(buffer));
        uniformBuffersMemory.emplace_back(std::move(bufferMem));
        uniformBuffersMapped.emplace_back(uniformBuffersMemory.back().mapMemory(0, bufferSize));
    }
}

void Buffer::updateUniformBuffer(uint32_t currentImage, vk::Extent2D swapChainExtent, CameraSec& appCamera, const Gui& appGui) {
    static auto startTime = std::chrono::high_resolution_clock::now();
    auto currentTime = std::chrono::high_resolution_clock::now();
    float time = std::chrono::duration<float, std::chrono::seconds::period>(currentTime - startTime).count();

    float aspectRatio = static_cast<float>(swapChainExtent.width) / static_cast<float>(swapChainExtent.height);

    UniformBufferObject ubo{};
    ubo.model = glm::rotate(glm::mat4(1.0f), glm::radians(appGui.modelRotationY), glm::vec3(0.0f, 1.0f, 0.0f));
    ubo.model = glm::scale(ubo.model, glm::vec3(appGui.modelScale));
    //ubo.model = glm::scale(glm::mat4(1.0f), glm::vec3(0.01f));
    ubo.view = appCamera.getViewMatrix();
    ubo.proj = appCamera.getProjectionMatrix(aspectRatio);
    //ubo.proj[1][1] *= -1;

    memcpy(uniformBuffersMapped[currentImage], &ubo, sizeof(ubo));
}


void Buffer::createDescriptorPool(VulkanContext& vkContext, Mesh& appMesh) {
    uint32_t matCount = static_cast<uint32_t>(appMesh.textures.size());

    std::array<vk::DescriptorPoolSize, 2> poolSize{
        { {
            .type = vk::DescriptorType::eUniformBuffer,
            .descriptorCount = MAX_FRAMES_IN_FLIGHT * matCount
        },
        {
            .type = vk::DescriptorType::eCombinedImageSampler,
            .descriptorCount = MAX_FRAMES_IN_FLIGHT * matCount
        } }
    };

    vk::DescriptorPoolCreateInfo poolInfo{
        .flags = vk::DescriptorPoolCreateFlagBits::eFreeDescriptorSet,
        .maxSets = MAX_FRAMES_IN_FLIGHT * matCount,
        .poolSizeCount = static_cast<uint32_t>(poolSize.size()),
        .pPoolSizes = poolSize.data()
    };

    descriptorPool = vk::raii::DescriptorPool(vkContext.device, poolInfo);
}

void Buffer::createDescriptorSets(VulkanContext& vkContext, Pipeline& appPipeline, Mesh& appMesh) {
    uint32_t matCount = static_cast<uint32_t>(appMesh.textures.size());
    descriptorSets.clear();
    descriptorSets.resize(MAX_FRAMES_IN_FLIGHT);

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        std::vector<vk::DescriptorSetLayout> layouts(matCount, *appPipeline.descriptorSetLayout);
        vk::DescriptorSetAllocateInfo allocInfo{
            .descriptorPool = descriptorPool,
            .descriptorSetCount = matCount,
            .pSetLayouts = layouts.data()
        };

        descriptorSets[i] = vkContext.device.allocateDescriptorSets(allocInfo);

        for (size_t m = 0; m < matCount; m++) {
            vk::DescriptorBufferInfo bufferInfo{
                .buffer = uniformBuffers[i],
                .offset = 0,
                .range = sizeof(UniformBufferObject)
            };
            vk::DescriptorImageInfo imageInfo{
                .sampler = appMesh.textures[m].textureSampler,
                .imageView = appMesh.textures[m].textureImageView,
                .imageLayout = vk::ImageLayout::eShaderReadOnlyOptimal
            };

            std::array<vk::WriteDescriptorSet, 2> descriptorWrites{
                { {
                    .dstSet = descriptorSets[i][m],
                    .dstBinding = 0,
                    .dstArrayElement = 0,
                    .descriptorCount = 1,
                    .descriptorType = vk::DescriptorType::eUniformBuffer,
                    .pBufferInfo = &bufferInfo
                },
                {
                    .dstSet = descriptorSets[i][m],
                    .dstBinding = 1,
                    .dstArrayElement = 0,
                    .descriptorCount = 1,
                    .descriptorType = vk::DescriptorType::eCombinedImageSampler,
                    .pImageInfo = &imageInfo
                } }
            };

            vkContext.device.updateDescriptorSets(descriptorWrites, {});
        }
    }
}


void Buffer::recordCommandBuffer(uint32_t imageIndex, SwapChain& appSwapChain, Pipeline& appPipeline, Mesh& appMesh, Gui& appGui) {
    auto& commandBuffer = commandBuffers[frameIndex];
    commandBuffer.begin({});

    transition_image_layout(
        appSwapChain.swapChainImages[imageIndex],
        vk::ImageLayout::eUndefined,
        vk::ImageLayout::eColorAttachmentOptimal,
        {},
        vk::AccessFlagBits2::eColorAttachmentWrite,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::ImageAspectFlagBits::eColor
    );

    transition_image_layout(
        *appSwapChain.depthImage,
        vk::ImageLayout::eUndefined,
        vk::ImageLayout::eDepthAttachmentOptimal,
        vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
        vk::AccessFlagBits2::eDepthStencilAttachmentWrite,
        vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
        vk::PipelineStageFlagBits2::eEarlyFragmentTests | vk::PipelineStageFlagBits2::eLateFragmentTests,
        vk::ImageAspectFlagBits::eDepth
    );

    //vk::ClearValue clearColor = vk::ClearColorValue(0.0f, 0.0f, 0.0f, 1.0f);
    vk::ClearValue clearColor = vk::ClearColorValue(appGui.clearColor[0], appGui.clearColor[1], appGui.clearColor[2], 1.0f);

    vk::ClearValue clearDepth = vk::ClearDepthStencilValue(1.0f, 0);

    vk::RenderingAttachmentInfo attachmentInfo = {
        .imageView = appSwapChain.swapChainImageViews[imageIndex],
        .imageLayout = vk::ImageLayout::eColorAttachmentOptimal,
        .loadOp = vk::AttachmentLoadOp::eClear,
        .storeOp = vk::AttachmentStoreOp::eStore,
        .clearValue = clearColor
    };

    vk::RenderingAttachmentInfo depthAttachmentInfo = {
        .imageView = appSwapChain.depthImageView,
        .imageLayout = vk::ImageLayout::eDepthAttachmentOptimal,
        .loadOp = vk::AttachmentLoadOp::eClear,
        .storeOp = vk::AttachmentStoreOp::eDontCare,
        .clearValue = clearDepth
    };

    vk::RenderingInfo renderingInfo = {
        .renderArea = { .offset = { 0, 0 }, .extent = appSwapChain.swapChainExtent },
        .layerCount = 1,
        .colorAttachmentCount = 1,
        .pColorAttachments = &attachmentInfo,
        .pDepthAttachment = &depthAttachmentInfo
    };

    commandBuffer.beginRendering(renderingInfo);

    auto& activePipeline = appGui.wireframeMode ? appPipeline.wireframePipeline : appPipeline.graphicsPipeline;
    commandBuffer.bindPipeline(vk::PipelineBindPoint::eGraphics, *activePipeline);

    commandBuffer.setViewport(0, vk::Viewport(0.0f, 0.0f, static_cast<float>(appSwapChain.swapChainExtent.width), static_cast<float>(appSwapChain.swapChainExtent.height), 0.0f, 1.0f));
    commandBuffer.setScissor(0, vk::Rect2D(vk::Offset2D(0, 0), appSwapChain.swapChainExtent));
    commandBuffer.bindVertexBuffers(0, *appMesh.vertexBuffer, { 0 });
    commandBuffer.bindIndexBuffer(*appMesh.indexBuffer, 0, vk::IndexTypeValue<decltype(appMesh.indices)::value_type>::value);
    for (const auto& sub : appMesh.subMeshes) {
        commandBuffer.bindDescriptorSets(
            vk::PipelineBindPoint::eGraphics,
            appPipeline.pipelineLayout,
            0,
            *descriptorSets[frameIndex][sub.materialId],
            nullptr
        );
        commandBuffer.drawIndexed(sub.indexCount, 1, sub.indexOffset, 0, 0);
    }

    for (const auto& sub : appMesh.subMeshes) {
        commandBuffer.bindDescriptorSets(
            vk::PipelineBindPoint::eGraphics,
            appPipeline.pipelineLayout,
            0,
            *descriptorSets[frameIndex][sub.materialId],
            nullptr
        );
        commandBuffer.drawIndexed(sub.indexCount, 1, sub.indexOffset, 0, 0);
    }

    // Рисуем окна ImGui поверх 3D-сцены
    appGui.render(commandBuffer);

    commandBuffer.endRendering();

    transition_image_layout(
        appSwapChain.swapChainImages[imageIndex],
        vk::ImageLayout::eColorAttachmentOptimal,
        vk::ImageLayout::ePresentSrcKHR,
        vk::AccessFlagBits2::eColorAttachmentWrite,
        {},
        vk::PipelineStageFlagBits2::eColorAttachmentOutput,
        vk::PipelineStageFlagBits2::eBottomOfPipe,
        vk::ImageAspectFlagBits::eColor
    );
    commandBuffer.end();
}

void Buffer::transition_image_layout(
    vk::Image               image,
    vk::ImageLayout         old_layout,
    vk::ImageLayout         new_layout,
    vk::AccessFlags2        src_access_mask,
    vk::AccessFlags2        dst_access_mask,
    vk::PipelineStageFlags2 src_stage_mask,
    vk::PipelineStageFlags2 dst_stage_mask,
    vk::ImageAspectFlags    image_aspect_flags)
{
    vk::ImageMemoryBarrier2 barrier = {
    .srcStageMask = src_stage_mask,
    .srcAccessMask = src_access_mask,
    .dstStageMask = dst_stage_mask,
    .dstAccessMask = dst_access_mask,
    .oldLayout = old_layout,
    .newLayout = new_layout,
    .srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED,
    .image = image,
    .subresourceRange = {
    .aspectMask = image_aspect_flags,
    .baseMipLevel = 0,
    .levelCount = 1,
    .baseArrayLayer = 0,
    .layerCount = 1
    }
    };
    vk::DependencyInfo dependency_info = {
    .dependencyFlags = {},
    .imageMemoryBarrierCount = 1,
    .pImageMemoryBarriers = &barrier
    };
    commandBuffers[frameIndex].pipelineBarrier2(dependency_info);
}

void Buffer::createSyncObjects(VulkanContext& vkContext, SwapChain& appSwapChain) {
    assert(presentCompleteSemaphores.empty() && renderFinishedSemaphores.empty() && inFlightFences.empty());

    for (size_t i = 0; i < appSwapChain.swapChainImages.size(); i++) {
        renderFinishedSemaphores.emplace_back(vkContext.device, vk::SemaphoreCreateInfo());
    }

    for (size_t i = 0; i < MAX_FRAMES_IN_FLIGHT; i++) {
        presentCompleteSemaphores.emplace_back(vkContext.device, vk::SemaphoreCreateInfo());
        inFlightFences.emplace_back(vkContext.device, vk::FenceCreateInfo{ .flags = vk::FenceCreateFlagBits::eSignaled });
    }
}



void Buffer::drawFrame(Window& appWindow, VulkanContext& vkContext, SwapChain& appSwapChain, Pipeline& appPipeline, Mesh& appMesh, CameraSec& appCamera, Gui& appGui) {
    auto fenceResult = vkContext.device.waitForFences(*inFlightFences[frameIndex], vk::True, UINT64_MAX);
    if (fenceResult != vk::Result::eSuccess) {
        throw std::runtime_error("failed to wait for fence!");
    }

    auto [result, imageIndex] = appSwapChain.swapChain.acquireNextImage(UINT64_MAX, *presentCompleteSemaphores[frameIndex], nullptr);

    if (result == vk::Result::eErrorOutOfDateKHR) {
        appSwapChain.recreateSwapChain(appWindow, vkContext);
        return;
    }
    if (result != vk::Result::eSuccess && result != vk::Result::eSuboptimalKHR) {
        assert(result == vk::Result::eTimeout || result == vk::Result::eNotReady);
        throw std::runtime_error("failed to acquire swap chain image!");
    }

    vkContext.device.resetFences(*inFlightFences[frameIndex]);

    updateUniformBuffer(frameIndex, appSwapChain.swapChainExtent, appCamera, appGui);

    commandBuffers[frameIndex].reset();
    recordCommandBuffer(imageIndex, appSwapChain, appPipeline, appMesh, appGui);

    vk::PipelineStageFlags waitDestinationStageMask(vk::PipelineStageFlagBits::eColorAttachmentOutput);
    const vk::SubmitInfo submitInfo{
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &*presentCompleteSemaphores[frameIndex],
        .pWaitDstStageMask = &waitDestinationStageMask,
        .commandBufferCount = 1,
        .pCommandBuffers = &*commandBuffers[frameIndex],
        .signalSemaphoreCount = 1,
        .pSignalSemaphores = &*renderFinishedSemaphores[imageIndex]
    };
    vkContext.queue.submit(submitInfo, *inFlightFences[frameIndex]);

    const vk::PresentInfoKHR presentInfoKHR{
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &*renderFinishedSemaphores[imageIndex],
        .swapchainCount = 1,
        .pSwapchains = &*appSwapChain.swapChain,
        .pImageIndices = &imageIndex
    };

    result = vkContext.queue.presentKHR(presentInfoKHR);
    if (result == vk::Result::eErrorOutOfDateKHR || result == vk::Result::eSuboptimalKHR) {
        appSwapChain.recreateSwapChain(appWindow, vkContext);
    }

    frameIndex = (frameIndex + 1) % MAX_FRAMES_IN_FLIGHT;
}