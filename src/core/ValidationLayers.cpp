#include "../../include/core/ValidationLayers.hpp"

#include <vulkan/vulkan.h>

#include <cstring>
#include <vector>

static const std::vector<const char*> validationLayers =
{
    "VK_LAYER_KHRONOS_validation"
};

bool ValidationLayers::CheckSupport()
{
    uint32_t layers = 0;

    vkEnumerateInstanceLayerProperties(
        &layers,
        nullptr
    );

    std::vector<VkLayerProperties> availableLayers(layers);

    vkEnumerateInstanceLayerProperties(
        &layers,
        availableLayers.data()
    );

    for (const char* l : validationLayers)
    {
        bool layerFound = false;

        for (const auto& layerProperties : availableLayers)
        {
            if (strcmp(l, layerProperties.layerName) == 0)
            {
                layerFound = true;
                break;
            }
        }

        if (!layerFound)
        {
            return false;
        }
    }

    return true;
}

const std::vector<const char*>&
ValidationLayers::GetRequiredLayers()
{
    return validationLayers;
}