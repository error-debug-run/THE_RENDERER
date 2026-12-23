#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct Transform
{
    glm::vec3 position{ 0.0f };
    glm::quat rotation{ 1.0f, 0.0f, 0.0f, 0.0f };  // identity (w, x, y, z)
    glm::vec3 scale{ 1.0f };

    glm::mat4 GetMatrix() const
    {
        return glm::translate(glm::mat4(1.0f), position)
            * glm::mat4_cast(rotation)
            * glm::scale(glm::mat4(1.0f), scale);   // T * R * S
    }

    // Convenience setters
    void SetEulerDegrees(const glm::vec3& degrees)
    {
        rotation = glm::quat(glm::radians(degrees));
    }

    void Rotate(float degrees, const glm::vec3& axis)
    {
        rotation = glm::normalize(
            glm::angleAxis(glm::radians(degrees), glm::normalize(axis)) * rotation);
    }
};