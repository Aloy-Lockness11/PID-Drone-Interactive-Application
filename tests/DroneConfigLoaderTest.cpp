#include <gtest/gtest.h>
#include <filesystem>
#include <stdexcept>
#include <toml++/toml.hpp>

#include "config/ConfigLoader.hpp"

//Loading the test configuration

TEST(DroneConfigLoaderTest, LoadsValidDroneConfig)
{
    const auto path =
        std::filesystem::path(TEST_PROJECT_ROOT) /
        "settings/drone.toml";

    DroneConfig config =
        ConfigLoader::loadDrone(path.string());

    EXPECT_FLOAT_EQ(config.massKg, 1.0f);
    EXPECT_FLOAT_EQ(config.motorArmLengthMetres, 0.22f);
    EXPECT_FLOAT_EQ(config.maxMotorThrustNewtons, 10.0f);
    EXPECT_FLOAT_EQ(config.pitchMomentOfInertia, 0.02f);
}

// Reject Negative mass

TEST(DroneConfigLoaderTest, RejectsNegativeMass)
{
    auto data = toml::parse(R"(
        [body]
        mass_kg = -1.0
        pitch_moment_of_inertia = 0.02

        [motors]
        arm_length_metres = 0.22
        max_thrust_newtons = 10.0
    )");

    EXPECT_THROW(
        ConfigLoader::parseDrone(data),
        std::runtime_error
    );
}

// Reject zero moment of inertia

TEST(DroneConfigLoaderTest, RejectsZeroMomentOfInertia)
{
    auto data = toml::parse(R"(
        [body]
        mass_kg = 1.0
        pitch_moment_of_inertia = 0.0

        [motors]
        arm_length_metres = 0.22
        max_thrust_newtons = 10.0
    )");

    EXPECT_THROW(
        ConfigLoader::parseDrone(data),
        std::runtime_error
    );
}


// Reject missing motor arm length

TEST(DroneConfigLoaderTest, RejectsMissingMotorArmLength)
{
    auto data = toml::parse(R"(
        [body]
        mass_kg = 1.0
        pitch_moment_of_inertia = 0.02

        [motors]
        max_thrust_newtons = 10.0
    )");

    EXPECT_THROW(
        ConfigLoader::parseDrone(data),
        std::runtime_error
    );
}

// Reject incorrect thrust type

TEST(DroneConfigLoaderTest, RejectsIncorrectThrustType)
{
    auto data = toml::parse(R"(
        [body]
        mass_kg = 1.0
        pitch_moment_of_inertia = 0.02

        [motors]
        arm_length_metres = 0.22
        max_thrust_newtons = "ten"
    )");

    EXPECT_THROW(
        ConfigLoader::parseDrone(data),
        std::runtime_error
    );
}

// Test valid but underpowered drone configuration


TEST(DroneConfigLoaderTest, AcceptsUnderpoweredDrone)
{
    auto data = toml::parse(R"(
        [body]
        mass_kg = 1.0
        pitch_moment_of_inertia = 0.02

        [motors]
        arm_length_metres = 0.22
        max_thrust_newtons = 3.0
    )");

    EXPECT_NO_THROW({
        DroneConfig config = ConfigLoader::parseDrone(data);

        EXPECT_FLOAT_EQ(
            config.maxMotorThrustNewtons,
            3.0f
        );
    });
}
