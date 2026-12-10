
#include <gtest/gtest.h>
#include <stdexcept>
#include <toml++/toml.hpp>
#include <filesystem>

#include "config/ConfigLoader.hpp"

// Verify that simulation settings load from disk
TEST(SimulationConfigLoaderTest, LoadsValidSimulationConfig)
{
    const auto path = std::filesystem::path(TEST_PROJECT_ROOT) /
        "settings/simulation.toml";

    SimulationTimingConfig config =
        ConfigLoader::loadSimulation(path.string());

    EXPECT_EQ(config.physicsUpdateHz, 120);
    EXPECT_DOUBLE_EQ(config.maxFrameTimeSeconds, 0.25);
}


TEST(SimulationConfigLoaderTest, RejectsZeroPhysicsFrequency)
{
    auto data = toml::parse(R"(
        [simulation]
        physics_update_hz = 0
        max_frame_time_seconds = 0.25
    )");

    EXPECT_THROW(
        ConfigLoader::parseSimulation(data),
        std::runtime_error
    );
}


TEST(SimulationConfigLoaderTest, RejectsNegativeMaxFrameTime)
{
    auto data = toml::parse(R"(
        [simulation]
        physics_update_hz = 120
        max_frame_time_seconds = -0.25
    )");

    EXPECT_THROW(
        ConfigLoader::parseSimulation(data),
        std::runtime_error
    );
}


TEST(SimulationConfigLoaderTest, RejectsExcessivePhysicsFrequency)
{
    auto data = toml::parse(R"(
        [simulation]
        physics_update_hz = 5000
        max_frame_time_seconds = 0.25
    )");

    EXPECT_THROW(
        ConfigLoader::parseSimulation(data),
        std::runtime_error
    );
}



TEST(SimulationConfigLoaderTest, RejectsMissingPhysicsFrequency)
{
    auto data = toml::parse(R"(
        [simulation]
        max_frame_time_seconds = 0.25
    )");

    EXPECT_THROW(
        ConfigLoader::parseSimulation(data),
        std::runtime_error
    );
}


