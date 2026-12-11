#include "config/ConfigLoader.hpp"
#include "engine/config/PhysicsConfigLoader.hpp"
#include "entities/Drone.hpp"
#include "simulation/FixedTimestep.hpp"

#include <exception>
#include <iostream>
#include <algorithm>
#include <SFML/Graphics.hpp>


int main()
{
    
    ControlsConfig controls;
    RenderingConfig config;
    PhysicsConfig physicsConfig;
    SimulationTimingConfig timingConfig;
    DroneConfig droneConfig;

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
        droneConfig =ConfigLoader::loadDrone(
            "settings/drone.toml"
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
    Drone drone(config, physicsConfig, droneConfig);

    sf::Clock clock;

    // Manages fixed physics updates independently of rendering
    FixedTimestep scheduler(timingConfig);
    
    // Window Set Framerate Limit
    window.setFramerateLimit(config.fpsLimit);

    while (window.isOpen())
    {
        //STEP 1: Calculate the time 

       
        // Measure elapsed real-world time
        const double frameTime =
            static_cast<double>(clock.restart().asSeconds());

        // Add elapsed time to the scheduler
        // FixedTimestep handles frame-time clamping internally
        scheduler.addFrameTime(frameTime);

        // Temporary graphical controls still use elapsed frame time
        const float dt = static_cast<float>(
            std::min(frameTime, timingConfig.maxFrameTimeSeconds)
        );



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
        

        // STEP 3: Run fixed physics updates
        while (scheduler.hasPendingStep())
        {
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

            // Update the drone's render position based on interpolation
            drone.update(static_cast<float>(scheduler.getFixedDt()));

            // Consume the completed physics step
            scheduler.consumeStep();
        }

        //STEP 4: Update the visual position using interpolation
        drone.updateRenderPosition(
            scheduler.getInterpolationAlpha()
        );

        //STEP 5: Clear the window before drawing
        window.clear(sf::Color::Black);


        //STEP 6: Draw the drone
        drone.draw(window);
        window.display();
    }

    return 0;
}