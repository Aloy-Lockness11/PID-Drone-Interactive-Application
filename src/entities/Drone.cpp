
#include "Drone.hpp"
#include <cmath>
#include <stdexcept>
#include "simulation/PhysicsStateInterpolator.hpp"


Drone::Drone(
    const RenderingConfig& renderingConfig,
    const PhysicsConfig& physicsConfig,
    const DroneConfig& droneConfig)
    : config(renderingConfig),
      droneConfig(droneConfig),
      physics(
          droneConfig.massKg,
          physicsConfig,
          droneConfig.pitchMomentOfInertia
      )
{
    

    // Position of the complete drone in the window
    setPosition({
        config.toScreenX(0.f),
        config.toScreenY(0.f)
    });

    // Initialise both snapshots from the starting physics state
    previousPhysicsState = physics.getSnapshot();
    currentPhysicsState = physics.getSnapshot();

    // Body
    body.setSize({50.f, 15.f});
    body.setFillColor(sf::Color(150, 150, 150));
    body.setOrigin({25.f, 7.5f});
    body.setPosition({0.f, 0.f});

    // Left arm
    leftArm.setSize({45.f, 3.f});
    leftArm.setFillColor(sf::Color(110, 120, 135));
    leftArm.setOrigin({45.f, 1.5f});
    leftArm.setPosition({0.f, 0.f});
    leftArm.setRotation(sf::degrees(12.f));

    // Right arm
    rightArm.setSize({45.f, 3.f});
    rightArm.setFillColor(sf::Color(110, 120, 135));
    rightArm.setOrigin({0.f, 1.5f});
    rightArm.setPosition({0.f, 0.f});
    rightArm.setRotation(sf::degrees(-12.f));

    // Motors
    leftMotor.setSize({6.f, 6.f});
    leftMotor.setFillColor(sf::Color(13, 72, 106));
    leftMotor.setOrigin({3.f, 3.f});
    leftMotor.setPosition({-44.f, -15.f});

    rightMotor.setSize({6.f, 6.f});
    rightMotor.setFillColor(sf::Color(13, 72, 106));
    rightMotor.setOrigin({3.f, 3.f});
    rightMotor.setPosition({44.f, -15.f});

    // Propellers
    leftPropeller.setSize({40.f, 2.5f});
    leftPropeller.setFillColor(sf::Color(80, 210, 240));
    leftPropeller.setOrigin({20.f, 1.25f});
    leftPropeller.setPosition({-44.f, -20.5f});

    rightPropeller.setSize({40.f, 2.5f});
    rightPropeller.setFillColor(sf::Color(80, 210, 240));
    rightPropeller.setOrigin({20.f, 1.25f});
    rightPropeller.setPosition({44.f, -20.5f});
}



void Drone::draw(sf::RenderWindow& window)
{
    sf::RenderStates states;
    states.transform = getTransform();

    window.draw(leftArm, states);
    window.draw(rightArm, states);

    window.draw(leftMotor, states);
    window.draw(rightMotor, states);

    window.draw(body, states);

    window.draw(leftPropeller, states);
    window.draw(rightPropeller, states);
}

void Drone::applyHorizontalForce(float force)
{
    physics.applyForce(force, 0.f);
}





void Drone::update(float dt)
{
    // Save the state before advancing physics
    previousPhysicsState = currentPhysicsState;

    // Calculate forces and torque from the motors
    const ForceTorque2D motorForces =
        FlightDynamics::calculateMotorForces(
            leftMotorThrustNewtons,
            rightMotorThrustNewtons,
            droneConfig.motorArmLengthMetres,
            physics.getAngleRadians()
        );

    // Apply the motor-generated forces and torque
    physics.applyForceTorque(motorForces);

    // Advance the actual physics simulation
    physics.update(dt);

    // Capture the newly calculated state
    currentPhysicsState = physics.getSnapshot();
}



void Drone::updateRenderPosition(double alpha)
{
    const PhysicsStateSnapshot interpolated =
        PhysicsStateInterpolator::interpolate(
            previousPhysicsState,
            currentPhysicsState,
            alpha
        );

    // Convert physical X position to screen pixels
    const float screenX =
        config.toScreenX(interpolated.positionX);

    // Keep temporary visual Y movement unchanged
    setPosition({screenX, getPosition().y});

    // Convert counterclockwise radians to SFML degrees
    constexpr float radiansToDegrees =
        180.0f / 3.14159265358979323846f;

    const float screenAngleDegrees =
        -interpolated.angleRadians * radiansToDegrees;

    setRotation(sf::degrees(screenAngleDegrees));
}



void Drone::setMotorThrust(
    float leftThrustNewtons,
    float rightThrustNewtons)
{
    if (!std::isfinite(leftThrustNewtons) ||
        !std::isfinite(rightThrustNewtons) ||
        leftThrustNewtons < 0.0f ||
        rightThrustNewtons < 0.0f ||
        leftThrustNewtons > droneConfig.maxMotorThrustNewtons ||
        rightThrustNewtons > droneConfig.maxMotorThrustNewtons)
    {
        throw std::invalid_argument(
            "Motor thrust must be finite and within motor limits"
        );
    }

    leftMotorThrustNewtons = leftThrustNewtons;
    rightMotorThrustNewtons = rightThrustNewtons;
}

