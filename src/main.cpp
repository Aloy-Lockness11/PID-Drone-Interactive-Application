#include "config/ConfigLoader.hpp"
#include "engine/config/PhysicsConfigLoader.hpp"
#include <exception>
#include <iostream>
#include <algorithm>
#include <SFML/Graphics.hpp>
#include "entities/Drone.hpp"

int main()
{
    
    ControlsConfig controls;
    RenderingConfig config;
    PhysicsConfig physicsConfig;
    SimulationTimingConfig timingConfig;

    try
    {
        controls = ConfigLoader::loadControls(
            "settings/controls.toml"
        );

        config = ConfigLoader::loadRendering(
            "settings/rendering.toml"
        );
        physicsConfig = PhysicsConfigLoader::loadPhysics(
            "src/engine/config/default_physics.toml",
            "settings/physics.toml"
        );
        timingConfig = ConfigLoader::loadSimulation(
            "settings/simulation.toml"
        );
    }
    catch (const std::exception& error)
    {
        std::cerr << "Failed to load configuration: "
                << error.what() << '\n';

        return 1;
    }



    // Initialize the SFML window
    
    sf::RenderWindow window(
        sf::VideoMode({
            config.windowWidth,
            config.windowHeight
        }),
        "Drone PID Simulator"
    );


    //Drone object setup and rendering configuration initialization
    Drone drone(config, physicsConfig);

    sf::Clock clock;

    const double fixedDt =
        1.0 / static_cast<double>(timingConfig.physicsUpdateHz);

    double accumulator = 0.0; // Accumulator that keeps track of the elapsed time for fixed-step physics updates

    
    // Window Set Framerate Limit
    window.setFramerateLimit(config.fpsLimit);

    while (window.isOpen())
    {
        //STEP 1: Calculate the time 

        // Get the elapsed time since the last frame and clamp it to the maximum frame time
        
        const double frameTime = std::min(
            static_cast<double>(clock.restart().asSeconds()),
            timingConfig.maxFrameTimeSeconds
        );
        
        // Add the frame time to the accumulator for fixed-step physics updates
        accumulator += frameTime;

        // Calculate the fixed-step physics updates based on the accumulator
        const float dt = static_cast<float>(frameTime);


        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }



        //STEP 2: Read keyboard input
        
        
        // Temporary direct vertical controls
        const float verticalMovement =
            controls.verticalSpeedMetresPerSecond *
            config.pixelsPerMetre * dt;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
        {
            drone.move({0.f, -verticalMovement});
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
        {
            drone.move({0.f, verticalMovement});
        }


        // Rotate the drone based on keyboard input
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Q))
        {
            drone.rotate(sf::degrees(
                -controls.pitchSpeedDegreesPerSecond * dt
            ));
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::E))
        {
            drone.rotate(sf::degrees(
                controls.pitchSpeedDegreesPerSecond * dt
            ));
        }



        //STEP 3: Update physics using a fixed timestep
        while (accumulator >= fixedDt)
        {
            // Apply horizontal forces for this physics step
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
            {
                drone.applyHorizontalForce(
                    -controls.horizontalForceNewtons
                );
            }

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
            {
                drone.applyHorizontalForce(
                    controls.horizontalForceNewtons
                );
            }

            // Advance physics by a fixed amount of time
            drone.update(static_cast<float>(fixedDt));

            // Subtract the time we've simulated
            accumulator -= fixedDt;
        }


        //STEP 4: Clear the window before drawing
        window.clear(sf::Color::Black);


        //STEP 5: Draw the drone
        drone.draw(window);

        window.display();
    }

    return 0;
}