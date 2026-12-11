
#pragma once

struct PhysicsStateSnapshot
{
    // Linear position (metres)
    float positionX = 0.0f;
    float positionY = 0.0f;

    // Linear velocity (metres per second)
    float velocityX = 0.0f;
    float velocityY = 0.0f;

    // Angular position (radians)
    float angleRadians = 0.0f;

    // Angular velocity (radians per second)
    float angularVelocityRadiansPerSecond = 0.0f;
};
