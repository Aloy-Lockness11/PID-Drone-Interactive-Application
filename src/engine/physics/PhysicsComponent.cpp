#include "PhysicsComponent.hpp"

#include <cmath>
#include <stdexcept>

PhysicsComponent::PhysicsComponent(
    float mass,
    const PhysicsConfig& config,
    float momentOfInertia)
    : config(config),
      mass(mass),
      momentOfInertia(momentOfInertia)
{
    if (!std::isfinite(momentOfInertia) ||
        momentOfInertia <= 0.0f)
    {
        throw std::invalid_argument(
            "Moment of inertia must be positive and finite"
        );
    }
}

void PhysicsComponent::applyForce(float fx, float fy)
{
    forceX += fx;
    forceY += fy;
}


void PhysicsComponent::update(float dt)
{

    // Apply linear damping to horizontal movement
    // F_damping = -m * k * v
    const float dampingForceX =
        -mass * config.linearDamping * velocityX;

    forceX += dampingForceX;

    // Apply gravitational force (negative Y direction)
    forceY -= mass * config.gravity;

    // Calculate acceleration using Newton's second law
    float accelerationX = forceX / mass;
    float accelerationY = forceY / mass;

    // Calculate displacement using constant acceleration
    positionX += velocityX * dt
               + 0.5f * accelerationX * dt * dt;

    positionY += velocityY * dt
               + 0.5f * accelerationY * dt * dt;

    // Update velocity
    velocityX += accelerationX * dt;
    velocityY += accelerationY * dt;


    // Calculate angular acceleration from accumulated torque
    const float angularAcceleration =
        torqueNewtonMetres / momentOfInertia;

    // Integrate angular position using current angular velocity
    angleRadians +=
        angularVelocityRadiansPerSecond * dt +
        0.5f * angularAcceleration * dt * dt;

    // Integrate angular velocity
    angularVelocityRadiansPerSecond +=
        angularAcceleration * dt;

    // Reset accumulated torque
    torqueNewtonMetres = 0.0f;

    // Reset accumulated forces
    forceX = 0.0f;
    forceY = 0.0f;


}

void PhysicsComponent::applyTorque(float torque)
{
    if (!std::isfinite(torque))
    {
        throw std::invalid_argument(
            "Applied torque must be finite"
        );
    }

    torqueNewtonMetres += torque;
}


float PhysicsComponent::getAngleRadians() const
{
    return angleRadians;
}

float PhysicsComponent::getAngularVelocityRadiansPerSecond() const
{
    return angularVelocityRadiansPerSecond;
}

// Apply a combined force and torque to the physics component
// This function ensures that both linear and rotational effects are applied consistently
void PhysicsComponent::applyForceTorque(
    const ForceTorque2D& result)
{
    if (!std::isfinite(result.forceXNewtons) ||
        !std::isfinite(result.forceYNewtons) ||
        !std::isfinite(result.torqueNewtonMetres))
    {
        throw std::invalid_argument(
            "ForceTorque2D values must be finite"
        );
    }

    applyForce(
        result.forceXNewtons,
        result.forceYNewtons
    );

    applyTorque(result.torqueNewtonMetres);
}


// NON PHYSICS LAWS
//----------------------------------------------------------------------------
//These functions focus on behavior that is not strictly governed by physics laws 
// Which helps ensure the component behaves within the confines of the software and system

// Settle horizontal velocity if it is below a certain threshold
// This prevents very small horizontal velocities from lingering due to floating-point inaccuracies
void PhysicsComponent::settleHorizontalVelocity(float threshold)
{
    if (threshold < 0.0f)
    {
        return;
    }

    if (std::abs(velocityX) < threshold)
    {
        velocityX = 0.0f;
    }
}


//GETTERS
//------------------

float PhysicsComponent::getPositionX() const
{
    return positionX;
}

float PhysicsComponent::getPositionY() const
{
    return positionY;
}

float PhysicsComponent::getVelocityX() const
{
    return velocityX;
}

float PhysicsComponent::getVelocityY() const
{
    return velocityY;
}

PhysicsStateSnapshot PhysicsComponent::getSnapshot() const
{
    
    return PhysicsStateSnapshot{
        positionX,
        positionY,
        velocityX,
        velocityY,
        angleRadians,
        angularVelocityRadiansPerSecond
    };

}


float PhysicsComponent::getMass() const
{
    return mass;
}




