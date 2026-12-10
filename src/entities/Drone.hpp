
#pragma once

#include <SFML/Graphics.hpp>
#include "config/RenderingConfig.hpp"
#include "engine/physics/PhysicsComponent.hpp"
#include "engine/config/PhysicsConfig.hpp"

class Drone : public sf::Transformable {
private:

    
    // Adds RenderingConfig to the drone for rendering purposes
    RenderingConfig config;

    // Adds PhysicsConfig to the drone for physics calculations
    PhysicsConfig physicsConfig;

    // Adds physics engine capabilities to the drone
    PhysicsComponent physics;

    sf::RectangleShape body;

    sf::RectangleShape leftArm;
    sf::RectangleShape rightArm;

    sf::RectangleShape leftMotor;
    sf::RectangleShape rightMotor;

    sf::RectangleShape leftPropeller;
    sf::RectangleShape rightPropeller;

public:

    //Constructor that initializes the drone with a given RenderingConfig and PhysicsConfig
    Drone(
        const RenderingConfig& renderingConfig,
        const PhysicsConfig& physicsConfig
    );

    // Set the horizontal acceleration of the drone
    void applyHorizontalForce(float force);
    void update(float dt);


    void draw(sf::RenderWindow& window);
};
