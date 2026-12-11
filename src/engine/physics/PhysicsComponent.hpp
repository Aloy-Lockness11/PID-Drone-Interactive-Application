
#pragma once

#include "engine/config/PhysicsConfig.hpp"
#include "engine/physics/PhysicsStateSnapshot.hpp"

class PhysicsComponent {
private:
    // Physics configuration
    PhysicsConfig config;

    // Physical properties
    float mass = 1.0f;

    // Position in metres
    float positionX = 0.0f;
    float positionY = 0.0f;

    // Velocity in metres per second
    float velocityX = 0.0f;
    float velocityY = 0.0f;

    // Accumulated forces in newtons
    float forceX = 0.0f;
    float forceY = 0.0f;

public:
    explicit PhysicsComponent(
        float mass = 1.0f,
        const PhysicsConfig& config = PhysicsConfig{}
    );

    void applyForce(float fx, float fy);
    void update(float dt);

    float getPositionX() const;
    float getPositionY() const;

    float getVelocityX() const;
    float getVelocityY() const;

    PhysicsStateSnapshot getSnapshot() const;

    float getMass() const;

    void settleHorizontalVelocity(float threshold);
};
