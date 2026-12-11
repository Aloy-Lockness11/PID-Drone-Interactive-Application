
#pragma once

#include "engine/config/PhysicsConfig.hpp"
#include "engine/physics/PhysicsStateSnapshot.hpp"

class PhysicsComponent {
private:
    // Physics configuration
    PhysicsConfig config;

    // Physical properties
    float mass = 1.0f;

    // Resistance to rotational acceleration (kg * m^2)
    float momentOfInertia = 1.0f;

    // Rotational state
    float angleRadians = 0.0f;
    float angularVelocityRadiansPerSecond = 0.0f;
    float torqueNewtonMetres = 0.0f;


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
        const PhysicsConfig& config = PhysicsConfig{},
        float momentOfInertia = 1.0f
    );

    
    void update(float dt);

    float getPositionX() const;
    float getPositionY() const;

    float getVelocityX() const;
    float getVelocityY() const;

    PhysicsStateSnapshot getSnapshot() const;

    float getMass() const;

    void settleHorizontalVelocity(float threshold);

    void applyForce(float fx, float fy);
    void applyTorque(float torqueNewtonMetres);

    float getAngleRadians() const;
    float getAngularVelocityRadiansPerSecond() const;

};
