
#pragma once

#include <SFML/Graphics.hpp>

#include "config/RenderingConfig.hpp"
#include "engine/physics/PhysicsComponent.hpp"
#include "engine/config/PhysicsConfig.hpp"
#include "engine/physics/PhysicsStateSnapshot.hpp"
#include "engine/dynamics/FlightDynamics.hpp"

#include "entities/config/DroneConfig.hpp"

class Drone : public sf::Transformable {
private:

    
    // Adds RenderingConfig to the drone for rendering purposes
    RenderingConfig config;
    // Adds physics engine capabilities to the drone
    PhysicsComponent physics;
    // Adds drone-specific configuration to the drone
    DroneConfig droneConfig;

    // Current thrust produced by each motor (N)
    float leftMotorThrustNewtons = 0.0f;
    float rightMotorThrustNewtons = 0.0f;

    // Physics state before the latest update
    PhysicsStateSnapshot previousPhysicsState;

    // Physics state after the latest update
    PhysicsStateSnapshot currentPhysicsState;


    sf::RectangleShape body;

    sf::RectangleShape leftArm;
    sf::RectangleShape rightArm;

    sf::RectangleShape leftMotor;
    sf::RectangleShape rightMotor;

    sf::RectangleShape leftPropeller;
    sf::RectangleShape rightPropeller;

public:

    //Constructor that initializes the drone with a given RenderingConfig, PhysicsConfig, and DroneConfig
    
    Drone(
        const RenderingConfig& renderingConfig,
        const PhysicsConfig& physicsConfig,
        const DroneConfig& droneConfig
    );


    // Apply a horizontal force in newtons
    void applyHorizontalForce(float force);
    
    // Sets the thrust for each motor (N)
    void setMotorThrust(
        float leftThrustNewtons,
        float rightThrustNewtons
    );
    
    // Updates the physics simulation by a time step
    void update(float dt);

    // Updates the visual position without modifying physics
    void updateRenderPosition(double alpha);

    void draw(sf::RenderWindow& window);

    
};
