
#pragma once

#include <string>
#include <toml++/toml.hpp>

#include "config/SimulationTimingConfig.hpp"
#include "config/ControlsConfig.hpp"
#include "config/RenderingConfig.hpp"
#include "entities/config/DroneConfig.hpp"

class ConfigLoader
{
public:
    // SIMULATION TIMING CONFIG
    // Load and parse the simulation timing configuration from a TOML file.
    static SimulationTimingConfig loadSimulation(
        const std::string& filePath
    );

    // Parse the simulation timing configuration from the TOML data.
    static SimulationTimingConfig parseSimulation(
        const toml::table& data
    );

    // CONTROLS CONFIG

    // Load the controls configuration from a TOML file.
    static ControlsConfig loadControls(
        const std::string& filePath
    );

    // Parse and validate the controls configuration from the TOML data.
    static ControlsConfig parseControls(
        const toml::table& data
    );

    // RENDERING CONFIG

    // Load the rendering configuration from a TOML file.
    static RenderingConfig loadRendering(
        const std::string& filePath
    );

    // Parse and validate the rendering configuration from the TOML data.
    static RenderingConfig parseRendering(
        const toml::table& data
    );

    // DRONE CONFIG
    // Load and parse the drone configuration from a TOML file.
    static DroneConfig loadDrone(
        const std::string& filePath
    );

    // Parse and validate the drone configuration from the TOML data.
    static DroneConfig parseDrone(
        const toml::table& data
    );
};
