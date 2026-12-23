#pragma once

#include <vector>

class ValidationLayers
{
public:
    static bool CheckSupport();

    static const std::vector<const char*>& GetRequiredLayers();
};