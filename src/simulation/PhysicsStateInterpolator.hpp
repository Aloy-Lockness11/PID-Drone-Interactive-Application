
#pragma once

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "engine/physics/PhysicsStateSnapshot.hpp"

class PhysicsStateInterpolator
{
public:
    static PhysicsStateSnapshot interpolate(
        const PhysicsStateSnapshot& previous,
        const PhysicsStateSnapshot& current,
        double alpha)
    {
        if (!std::isfinite(alpha)) {
            throw std::invalid_argument("Interpolation alpha must be finite");
        }

        const float t = static_cast<float>(
            std::clamp(alpha, 0.0, 1.0)
        );

        PhysicsStateSnapshot result;

        result.positionX =
            previous.positionX +
            (current.positionX - previous.positionX) * t;

        result.positionY =
            previous.positionY +
            (current.positionY - previous.positionY) * t;

        result.velocityX =
            previous.velocityX +
            (current.velocityX - previous.velocityX) * t;

        result.velocityY =
            previous.velocityY +
            (current.velocityY - previous.velocityY) * t;

        
        result.angleRadians =
            previous.angleRadians +
            (current.angleRadians - previous.angleRadians) * t;

        result.angularVelocityRadiansPerSecond =
            previous.angularVelocityRadiansPerSecond +
            (current.angularVelocityRadiansPerSecond -
            previous.angularVelocityRadiansPerSecond) * t;
            

        return result;
    }
};
