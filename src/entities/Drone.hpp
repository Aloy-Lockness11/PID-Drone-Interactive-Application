
#pragma once

#include <SFML/Graphics.hpp>

#include "config/RenderingConfig.hpp"
#include "engine/physics/PhysicsComponent.hpp"
#include "engine/config/PhysicsConfig.hpp"
#include "engine/physics/PhysicsStateSnapshot.hpp"

#include "entities/config/DroneConfig.hpp"

class Drone : public sf::Transformable {
private:

    
    // Adds RenderingConfig to the drone for rendering purposes
    RenderingConfig config;
    // Adds physics engine capabilities to the drone
    PhysicsComponent physics;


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
    void update(float dt);

    // Updates the visual position without modifying physics
    void updateRenderPosition(double alpha);

    void draw(sf::RenderWindow& window);
};
