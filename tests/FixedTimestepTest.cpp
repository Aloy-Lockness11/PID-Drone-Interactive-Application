
#include <gtest/gtest.h>

#include "simulation/FixedTimestep.hpp"
#include "engine/physics/PhysicsComponent.hpp"

#include <limits>
#include <stdexcept>

// Test that the fixed timestep scheduler produces consistent physics steps across different frame rates
TEST(FixedTimestepTest, ConsistentPhysicsStepsAcrossFrameRates)
{
    SimulationTimingConfig config{
        120,    // Physics frequency in Hz
        0.25    // Maximum frame time in seconds
    };

    FixedTimestep at60FPS(config);
    FixedTimestep at120FPS(config);

    const double fixedDt = 1.0 / config.physicsUpdateHz;

    int stepsAt60FPS = 0;
    int stepsAt120FPS = 0;

    // Simulate one second at 60 FPS
    for (int frame = 0; frame < 60; ++frame)
    {
        at60FPS.addFrameTime(2.0 * fixedDt);

        while (at60FPS.hasPendingStep())
        {
            at60FPS.consumeStep();
            ++stepsAt60FPS;
        }
    }

    // Simulate one second at 120 FPS
    for (int frame = 0; frame < 120; ++frame)
    {
        at120FPS.addFrameTime(fixedDt);

        while (at120FPS.hasPendingStep())
        {
            at120FPS.consumeStep();
            ++stepsAt120FPS;
        }
    }

    EXPECT_EQ(stepsAt60FPS, 120);
    EXPECT_EQ(stepsAt120FPS, 120);
    EXPECT_EQ(stepsAt60FPS, stepsAt120FPS);
}

// Test that leftover frame time is correctly preserved between frames
TEST(FixedTimestepTest, PreservesLeftoverFrameTime)
{
    SimulationTimingConfig config{
        120,
        0.25
    };

    FixedTimestep scheduler(config);

    // First frame: 5 milliseconds
    scheduler.addFrameTime(0.005);

    // Not enough accumulated time for a physics step
    EXPECT_FALSE(scheduler.hasPendingStep());

    // Second frame: another 5 milliseconds
    scheduler.addFrameTime(0.005);

    // Accumulated time is now 10 ms
    EXPECT_TRUE(scheduler.hasPendingStep());

    // Consume one physics update (approximately 8.33 ms)
    scheduler.consumeStep();

    // Only approximately 1.67 ms remains
    EXPECT_FALSE(scheduler.hasPendingStep());

    // Another 7 ms makes the total sufficient again
    scheduler.addFrameTime(0.007);

    EXPECT_TRUE(scheduler.hasPendingStep());
}


// Test that long frame times are clamped to the maximum allowed frame time
TEST(FixedTimestepTest, ClampsLongFrameTime)
{
    SimulationTimingConfig config{
        120,
        0.25
    };

    FixedTimestep scheduler(config);

    // Simulate a two-second rendering stall
    scheduler.addFrameTime(2.0);

    int physicsSteps = 0;

    while (scheduler.hasPendingStep())
    {
        scheduler.consumeStep();
        ++physicsSteps;
    }

    // Only 0.25 seconds should be simulated
    EXPECT_EQ(physicsSteps, 30);

    // All complete physics steps have been processed
    EXPECT_FALSE(scheduler.hasPendingStep());
}


// Test that negative elapsed time is rejected
TEST(FixedTimestepTest, RejectsNegativeElapsedTime)
{
    SimulationTimingConfig config{120, 0.25};
    FixedTimestep scheduler(config);

    EXPECT_THROW(
        scheduler.addFrameTime(-0.1),
        std::invalid_argument
    );
}

// Test that non-finite elapsed time (NaN or infinity) is rejected
TEST(FixedTimestepTest, RejectsNonFiniteElapsedTime)
{
    SimulationTimingConfig config{120, 0.25};
    FixedTimestep scheduler(config);

    const double nan =
        std::numeric_limits<double>::quiet_NaN();

    const double infinity =
        std::numeric_limits<double>::infinity();

    EXPECT_THROW(
        scheduler.addFrameTime(nan),
        std::invalid_argument
    );

    EXPECT_THROW(
        scheduler.addFrameTime(infinity),
        std::invalid_argument
    );
}

// Test that physics results are independent of render FPS
TEST(FixedTimestepTest, PhysicsResultsIndependentOfRenderFPS)
{
    SimulationTimingConfig timing{120, 0.25};

    PhysicsConfig physicsConfig;
    physicsConfig.linearDamping = 0.5f;

    FixedTimestep scheduler60(timing);
    FixedTimestep scheduler120(timing);

    PhysicsComponent physics60(1.0f, physicsConfig);
    PhysicsComponent physics120(1.0f, physicsConfig);

    // Advance one second using 60 rendered frames
    for (int frame = 0; frame < 60; ++frame)
    {
        scheduler60.addFrameTime(1.0 / 60.0);

        while (scheduler60.hasPendingStep())
        {
            physics60.applyForce(4.0f, 0.0f);
            physics60.update(
                static_cast<float>(scheduler60.getFixedDt())
            );

            scheduler60.consumeStep();
        }
    }

    // Advance one second using 120 rendered frames
    for (int frame = 0; frame < 120; ++frame)
    {
        scheduler120.addFrameTime(1.0 / 120.0);

        while (scheduler120.hasPendingStep())
        {
            physics120.applyForce(4.0f, 0.0f);
            physics120.update(
                static_cast<float>(scheduler120.getFixedDt())
            );

            scheduler120.consumeStep();
        }
    }

    EXPECT_NEAR(
        physics60.getPositionX(),
        physics120.getPositionX(),
        0.0001f
    );

    EXPECT_NEAR(
        physics60.getVelocityX(),
        physics120.getVelocityX(),
        0.0001f
    );
}

// Test that the interpolation alpha is calculated correctly
TEST(FixedTimestepTest, CalculatesInterpolationAlpha)
{
    SimulationTimingConfig config{120, 0.25};
    FixedTimestep scheduler(config);

    const double fixedDt = scheduler.getFixedDt();

    // Add enough time for one and a half physics steps
    scheduler.addFrameTime(1.5 * fixedDt);

    // One complete physics step is available
    EXPECT_TRUE(scheduler.hasPendingStep());
    scheduler.consumeStep();

    // Half a physics step remains
    EXPECT_FALSE(scheduler.hasPendingStep());

    EXPECT_NEAR(
        scheduler.getInterpolationAlpha(),
        0.5,
        1e-9
    );
}
