#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

#include "engine/dynamics/FlightDynamics.hpp"

//Equal motor thrust should result in zero pitch torque

TEST(FlightDynamicsTest, EqualThrustProducesNoTorque)
{
    const auto result =
        FlightDynamics::calculateMotorForces(
            5.0f,
            5.0f,
            0.22f
        );

    EXPECT_FLOAT_EQ(result.forceXNewtons, 0.0f);
    EXPECT_FLOAT_EQ(result.forceYNewtons, 10.0f);
    EXPECT_FLOAT_EQ(result.torqueNewtonMetres, 0.0f);
}


//Unequal motor thrust should result in non-zero pitch torque


TEST(FlightDynamicsTest, UnequalThrustProducesOppositeTorques)
{
    const auto rightStronger =
        FlightDynamics::calculateMotorForces(
            4.0f, 6.0f, 0.25f
        );

    const auto leftStronger =
        FlightDynamics::calculateMotorForces(
            6.0f, 4.0f, 0.25f
        );

    // Both combinations produce the same total thrust
    EXPECT_FLOAT_EQ(rightStronger.forceYNewtons, 10.0f);
    EXPECT_FLOAT_EQ(leftStronger.forceYNewtons, 10.0f);

    // Swapping motor thrust reverses torque
    EXPECT_FLOAT_EQ(
        rightStronger.torqueNewtonMetres, 0.5f
    );

    EXPECT_FLOAT_EQ(
        leftStronger.torqueNewtonMetres, -0.5f
    );
}

//Zero motor thrust should result in zero forces and torque

TEST(FlightDynamicsTest, ZeroThrustProducesZeroForceAndTorque)
{
    const auto result =
        FlightDynamics::calculateMotorForces(
            0.0f, 0.0f, 0.22f
        );

    EXPECT_FLOAT_EQ(result.forceXNewtons, 0.0f);
    EXPECT_FLOAT_EQ(result.forceYNewtons, 0.0f);
    EXPECT_FLOAT_EQ(result.torqueNewtonMetres, 0.0f);
}

//invalid inputs should throw an exception


TEST(FlightDynamicsTest, RejectsInvalidInputs)
{
    const float infinity =
        std::numeric_limits<float>::infinity();

    const float nan =
        std::numeric_limits<float>::quiet_NaN();

    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            -1.0f, 5.0f, 0.22f
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            5.0f, -1.0f, 0.22f
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            5.0f, 5.0f, 0.0f
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            infinity, 5.0f, 0.22f
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            5.0f, nan, 0.22f
        ),
        std::invalid_argument
    );
}

//Overflow protection should throw an exception

TEST(FlightDynamicsTest, RejectsResultOverflow)
{
    const float maximum =
        std::numeric_limits<float>::max();

    // Two individually valid forces whose sum is too large
    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            maximum, maximum, 0.22f
        ),
        std::invalid_argument
    );

    // A valid thrust and arm length whose product
    // produces an unrepresentable torque
    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            0.0f, maximum, maximum
        ),
        std::invalid_argument
    );
}

//Thrust rotates with pitch angle

TEST(FlightDynamicsTest, ThrustRotatesWithPitch)
{
    constexpr float pi =
        3.14159265358979323846f;

    constexpr float tolerance = 1e-5f;

    // Level: all thrust points upward
    const auto level =
        FlightDynamics::calculateMotorForces(
            5.0f, 5.0f, 0.22f, 0.0f
        );

    EXPECT_NEAR(level.forceXNewtons, 0.0f, tolerance);
    EXPECT_NEAR(level.forceYNewtons, 10.0f, tolerance);

    // +45 degrees: thrust points upward and left
    const auto tilted =
        FlightDynamics::calculateMotorForces(
            5.0f, 5.0f, 0.22f, pi / 4.0f
        );

    EXPECT_NEAR(tilted.forceXNewtons, -7.071068f, tolerance);
    EXPECT_NEAR(tilted.forceYNewtons, 7.071068f, tolerance);

    // +90 degrees: all thrust points left
    const auto sideways =
        FlightDynamics::calculateMotorForces(
            5.0f, 5.0f, 0.22f, pi / 2.0f
        );

    EXPECT_NEAR(sideways.forceXNewtons, -10.0f, tolerance);
    EXPECT_NEAR(sideways.forceYNewtons, 0.0f, tolerance);
}


//Test invalid pitch angles

TEST(FlightDynamicsTest, RejectsNonFinitePitch)
{
    const float infinity =
        std::numeric_limits<float>::infinity();

    const float nan =
        std::numeric_limits<float>::quiet_NaN();

    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            5.0f, 5.0f, 0.22f, infinity
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        FlightDynamics::calculateMotorForces(
            5.0f, 5.0f, 0.22f, nan
        ),
        std::invalid_argument
    );
}
