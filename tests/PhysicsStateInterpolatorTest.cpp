
#include <gtest/gtest.h>
#include <limits>
#include <stdexcept>

#include "simulation/PhysicsStateInterpolator.hpp"

// Tests for the PhysicsStateInterpolator class
TEST(PhysicsStateInterpolatorTest, InterpolatesMidpoint)
{
    PhysicsStateSnapshot previous{
        0.0f, 0.0f,  // Position X, Y
        0.0f, 0.0f   // Velocity X, Y
    };

    PhysicsStateSnapshot current{
        10.0f, 20.0f, // Position X, Y
        4.0f, 8.0f    // Velocity X, Y
    };

    PhysicsStateSnapshot result =
        PhysicsStateInterpolator::interpolate(
            previous,
            current,
            0.5
        );

    EXPECT_FLOAT_EQ(result.positionX, 5.0f);
    EXPECT_FLOAT_EQ(result.positionY, 10.0f);

    EXPECT_FLOAT_EQ(result.velocityX, 2.0f);
    EXPECT_FLOAT_EQ(result.velocityY, 4.0f);
}

// Tests that the interpolator returns the previous state at alpha = 0 and the current state at alpha = 1
TEST(PhysicsStateInterpolatorTest, ReturnsPreviousAndCurrentAtEndpoints)
{
    PhysicsStateSnapshot previous{
        2.0f, 3.0f,
        1.0f, 2.0f
    };

    PhysicsStateSnapshot current{
        8.0f, 9.0f,
        5.0f, 6.0f
    };

    const auto atStart =
        PhysicsStateInterpolator::interpolate(
            previous, current, 0.0
        );

    const auto atEnd =
        PhysicsStateInterpolator::interpolate(
            previous, current, 1.0
        );

    EXPECT_FLOAT_EQ(atStart.positionX, 2.0f);
    EXPECT_FLOAT_EQ(atStart.positionY, 3.0f);
    EXPECT_FLOAT_EQ(atStart.velocityX, 1.0f);
    EXPECT_FLOAT_EQ(atStart.velocityY, 2.0f);

    EXPECT_FLOAT_EQ(atEnd.positionX, 8.0f);
    EXPECT_FLOAT_EQ(atEnd.positionY, 9.0f);
    EXPECT_FLOAT_EQ(atEnd.velocityX, 5.0f);
    EXPECT_FLOAT_EQ(atEnd.velocityY, 6.0f);
}

// Tests that the interpolation factor is clamped to the range [0, 1]

TEST(PhysicsStateInterpolatorTest, ClampsInterpolationFactor)
{
    PhysicsStateSnapshot previous{
        2.0f, 4.0f,
        1.0f, 2.0f
    };

    PhysicsStateSnapshot current{
        8.0f, 10.0f,
        5.0f, 6.0f
    };

    const auto belowRange =
        PhysicsStateInterpolator::interpolate(
            previous, current, -0.5
        );

    const auto aboveRange =
        PhysicsStateInterpolator::interpolate(
            previous, current, 1.5
        );

    // Negative alpha is clamped to 0
    EXPECT_FLOAT_EQ(belowRange.positionX, 2.0f);
    EXPECT_FLOAT_EQ(belowRange.positionY, 4.0f);

    // Alpha greater than 1 is clamped to 1
    EXPECT_FLOAT_EQ(aboveRange.positionX, 8.0f);
    EXPECT_FLOAT_EQ(aboveRange.positionY, 10.0f);
}

// Tests that the interpolator rejects non-finite alpha values (NaN and infinity)
TEST(PhysicsStateInterpolatorTest, RejectsNonFiniteAlpha)
{
    PhysicsStateSnapshot previous{};
    PhysicsStateSnapshot current{
        10.0f, 20.0f,
        4.0f, 8.0f
    };

    const double nan =
        std::numeric_limits<double>::quiet_NaN();

    const double infinity =
        std::numeric_limits<double>::infinity();

    EXPECT_THROW(
        PhysicsStateInterpolator::interpolate(
            previous, current, nan
        ),
        std::invalid_argument
    );

    EXPECT_THROW(
        PhysicsStateInterpolator::interpolate(
            previous, current, infinity
        ),
        std::invalid_argument
    );
}

// Tests that the interpolator correctly interpolates angular state
TEST(PhysicsStateInterpolatorTest, InterpolatesAngularState)
{
    PhysicsStateSnapshot previous{};
    previous.angleRadians = 0.0f;
    previous.angularVelocityRadiansPerSecond = 2.0f;

    PhysicsStateSnapshot current{};
    current.angleRadians = 1.0f;
    current.angularVelocityRadiansPerSecond = 6.0f;

    const auto result =
        PhysicsStateInterpolator::interpolate(
            previous,
            current,
            0.5
        );

    EXPECT_FLOAT_EQ(result.angleRadians, 0.5f);

    EXPECT_FLOAT_EQ(
        result.angularVelocityRadiansPerSecond,
        4.0f
    );
}

