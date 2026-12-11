
#include <gtest/gtest.h>
#include "engine/physics/PhysicsComponent.hpp"

// Test that a newly created PhysicsComponent starts at rest with zero velocity and position.
TEST(PhysicsComponentTest, StartsAtRest)
{
    PhysicsComponent physics;

    EXPECT_FLOAT_EQ(0.0f, physics.getVelocityX());
    EXPECT_FLOAT_EQ(0.0f, physics.getVelocityY());

    EXPECT_FLOAT_EQ(0.0f, physics.getPositionX());
    EXPECT_FLOAT_EQ(0.0f, physics.getPositionY());
}


// Test that applying a force changes the velocity

TEST(PhysicsComponentTest, ForceChangesVelocity)
{
    PhysicsConfig config;
    config.gravity = 0.0f;

    PhysicsComponent physics(1.0f, config);

    // Apply a horizontal force of 10 newtons
    physics.applyForce(10.0f, 0.0f);

    // Simulate one second
    physics.update(1.0f);

    // Expected horizontal velocity: 10 m/s
    EXPECT_FLOAT_EQ(10.0f, physics.getVelocityX());

    // No vertical force or gravity
    EXPECT_FLOAT_EQ(0.0f, physics.getVelocityY());
}



// Test that applying a force changes the position using constant acceleration formula 
TEST(PhysicsComponentTest, ForceChangesPosition)
{
    PhysicsConfig config;
    config.gravity = 0.0f;

    PhysicsComponent physics(1.0f, config);

    // Apply 10 newtons to our default 1 kg object
    physics.applyForce(10.0f, 0.0f);

    // Simulate one second
    physics.update(1.0f);

    // Expected displacement: 0.5 * 10 * 1^2 = 5 metres
    EXPECT_NEAR(5.0f, physics.getPositionX(), 0.0001f);

    // No vertical force or velocity
    EXPECT_FLOAT_EQ(0.0f, physics.getPositionY());
}


// Test that applying multiple forces accumulates correctly
TEST(PhysicsComponentTest, ForcesAccumulate)
{
    PhysicsComponent physics;

    // Two forces acting in the same direction
    physics.applyForce(5.0f, 0.0f);
    physics.applyForce(5.0f, 0.0f);

    physics.update(1.0f);

    // Combined force = 10 N, mass = 1 kg
    EXPECT_FLOAT_EQ(10.0f, physics.getVelocityX());
    EXPECT_NEAR(5.0f, physics.getPositionX(), 0.0001f);
}


// Test that whether forces reset after each update
TEST(PhysicsComponentTest, ForcesResetAfterUpdate)
{
    PhysicsConfig config;
    config.linearDamping = 0.0f;

    PhysicsComponent physics(1.0f, config);

    // Apply 10 N during the first simulation step
    physics.applyForce(10.0f, 0.0f);
    physics.update(1.0f);

    EXPECT_FLOAT_EQ(10.0f, physics.getVelocityX());
    EXPECT_NEAR(5.0f, physics.getPositionX(), 0.0001f);

    // Second step: no additional force
    physics.update(1.0f);

    // Velocity remains constant without forces
    EXPECT_FLOAT_EQ(10.0f, physics.getVelocityX());

    // Position increases another 10 metres
    EXPECT_NEAR(15.0f, physics.getPositionX(), 0.0001f);
}


// Test that the physics component correctly applies linear damping
TEST(PhysicsComponentTest, AppliesConfiguredDamping)
{
    // Configure the physics component
    PhysicsConfig config;
    config.linearDamping = 0.5f;

    PhysicsComponent physics(1.0f, config);

    // Accelerate the object from rest
    physics.applyForce(10.0f, 0.0f);
    physics.update(0.1f);

    const float initialVelocity = physics.getVelocityX();

    // Release the force and allow damping to act
    physics.update(0.1f);

    const float finalVelocity = physics.getVelocityX();

    // The object should slow down
    EXPECT_GT(initialVelocity, 0.0f);
    EXPECT_GT(finalVelocity, 0.0f);
    EXPECT_LT(finalVelocity, initialVelocity);
}

TEST(PhysicsComponentTest, SettlesSmallHorizontalVelocity)
{
    PhysicsComponent physics;

    // Generate a small velocity of 0.02 m/s
    physics.applyForce(0.02f, 0.0f);
    physics.update(1.0f);

    physics.settleHorizontalVelocity(0.05f);

    EXPECT_FLOAT_EQ(0.0f, physics.getVelocityX());
}

// Test that significant horizontal velocity is preserved when above the threshold
TEST(PhysicsComponentTest, PreservesSignificantVelocity)
{
    PhysicsComponent physics;

    physics.applyForce(2.0f, 0.0f);
    physics.update(1.0f);

    physics.settleHorizontalVelocity(0.05f);

    EXPECT_FLOAT_EQ(2.0f, physics.getVelocityX());
}

// Test that the physics component correctly accumulates velocity at high update frequency
TEST(PhysicsComponentTest, AccumulatesVelocityAtHighUpdateFrequency)
{
    PhysicsConfig config;
    config.linearDamping = 0.0f;

    PhysicsComponent physics(1.0f, config);

    constexpr float dt = 1.0f / 120.0f;
    constexpr float force = 4.0f;

    // Apply the same force for one second
    for (int step = 0; step < 120; ++step)
    {
        physics.applyForce(force, 0.0f);
        physics.update(dt);
    }

    // F = ma, so 4 N / 1 kg = 4 m/s².
    // After one second, velocity should be 4 m/s.
    EXPECT_NEAR(physics.getVelocityX(), 4.0f, 0.0001f);
}


TEST(PhysicsComponentTest, SnapshotPreservesCapturedState)
{
    // Disable damping to isolate motion
    PhysicsConfig config;
    config.linearDamping = 0.0f;

    PhysicsComponent physics(1.0f, config);

    // Accelerate the object for one second
    physics.applyForce(10.0f, 0.0f);
    physics.update(1.0f);

    // Capture the current physical state
    const PhysicsStateSnapshot snapshot = physics.getSnapshot();

    // Advance the simulation further
    physics.applyForce(10.0f, 0.0f);
    physics.update(1.0f);

    // The original snapshot must remain unchanged
    EXPECT_FLOAT_EQ(snapshot.positionX, 5.0f);
    EXPECT_FLOAT_EQ(snapshot.velocityX, 10.0f);

    // The actual physics component should have moved
    EXPECT_FLOAT_EQ(physics.getPositionX(), 20.0f);
    EXPECT_FLOAT_EQ(physics.getVelocityX(), 20.0f);
}


// ROTATIONAL MOTION

TEST(PhysicsComponentTest, AppliedTorqueProducesAngularMotion)
{
    PhysicsConfig config;
    config.linearDamping = 0.0f;

    // Mass = 1 kg, moment of inertia = 0.02 kg*m²
    PhysicsComponent physics(1.0f, config, 0.02f);

    // Apply 0.4 N*m for one second
    physics.applyTorque(0.4f);
    physics.update(1.0f);

    // Angular acceleration = 0.4 / 0.02 = 20 rad/s²
    // Starting from rest:
    // angle = 0.5 * 20 * 1² = 10 radians
    // angular velocity = 20 * 1 = 20 rad/s

    EXPECT_NEAR(physics.getAngleRadians(), 10.0f, 1e-5f);

    EXPECT_NEAR(
        physics.getAngularVelocityRadiansPerSecond(),
        20.0f,
        1e-5f
    );
}

// Torque should be cleared after each update
TEST(PhysicsComponentTest, TorqueIsClearedAfterEachUpdate)
{
    PhysicsConfig config;
    config.linearDamping = 0.0f;

    PhysicsComponent physics(1.0f, config, 1.0f);

    physics.applyTorque(2.0f);
    physics.update(1.0f);

    EXPECT_FLOAT_EQ(physics.getAngleRadians(), 1.0f);
    EXPECT_FLOAT_EQ(
        physics.getAngularVelocityRadiansPerSecond(),
        2.0f
    );

    // No new torque is applied
    physics.update(1.0f);

    // Velocity stays constant, so angle keeps increasing
    EXPECT_FLOAT_EQ(physics.getAngleRadians(), 3.0f);
    EXPECT_FLOAT_EQ(
        physics.getAngularVelocityRadiansPerSecond(),
        2.0f
    );
}

//Test snapshot captures angular state as well

TEST(PhysicsComponentTest, SnapshotCapturesAngularState)
{
    PhysicsConfig config;
    config.linearDamping = 0.0f;

    PhysicsComponent physics(1.0f, config, 0.02f);

    physics.applyTorque(0.4f);
    physics.update(1.0f);

    const auto snapshot = physics.getSnapshot();

    EXPECT_NEAR(snapshot.angleRadians, 10.0f, 1e-5f);

    EXPECT_NEAR(
        snapshot.angularVelocityRadiansPerSecond,
        20.0f,
        1e-5f
    );

    // Advance physics without applying additional torque
    physics.update(1.0f);

    // The previously captured snapshot must remain unchanged
    EXPECT_NEAR(snapshot.angleRadians, 10.0f, 1e-5f);

    EXPECT_NEAR(
        physics.getAngleRadians(),
        30.0f,
        1e-5f
    );
}


// ApplyForceTorque should correctly apply both force and torque

TEST(PhysicsComponentTest, AppliesCombinedForceAndTorque)
{
    PhysicsConfig config;
    config.linearDamping = 0.0f;
    config.gravity = 0.0f;
    
    // Mass = 2 kg, inertia = 0.5 kg*m²
    PhysicsComponent physics(2.0f, config, 0.5f);

    ForceTorque2D result;
    result.forceXNewtons = 4.0f;
    result.forceYNewtons = 6.0f;
    result.torqueNewtonMetres = 2.0f;

    physics.applyForceTorque(result);
    physics.update(1.0f);

    // Linear acceleration:
    // ax = 4 / 2 = 2 m/s²
    // ay = 6 / 2 = 3 m/s²
    EXPECT_NEAR(physics.getPositionX(), 1.0f, 1e-5f);
    EXPECT_NEAR(physics.getPositionY(), 1.5f, 1e-5f);

    // Angular acceleration:
    // alpha = 2 / 0.5 = 4 rad/s²
    EXPECT_NEAR(physics.getAngleRadians(), 2.0f, 1e-5f);

    EXPECT_NEAR(
        physics.getAngularVelocityRadiansPerSecond(),
        4.0f,
        1e-5f
    );
}

//Test object in free fall under gravity


TEST(PhysicsComponentTest, GravityAcceleratesObjectDownward)
{
    PhysicsConfig config;
    config.gravity = 9.81f;
    config.linearDamping = 0.0f;

    PhysicsComponent physics(2.0f, config);

    // Start at rest and simulate one second
    physics.update(1.0f);

    // Velocity = -g * t
    EXPECT_NEAR(
        physics.getVelocityY(),
        -9.81f,
        1e-5f
    );

    // Position = 0.5 * (-g) * t²
    EXPECT_NEAR(
        physics.getPositionY(),
        -4.905f,
        1e-5f
    );
}

// Test whether upward force counteracts gravity (floating object)


TEST(PhysicsComponentTest, UpwardForceCanBalanceGravity)
{
    PhysicsConfig config;
    config.gravity = 9.81f;
    config.linearDamping = 0.0f;

    PhysicsComponent physics(1.0f, config);

    // Apply an upward force equal to the object's weight
    physics.applyForce(0.0f, 9.81f);

    physics.update(1.0f);

    EXPECT_NEAR(physics.getPositionY(), 0.0f, 1e-5f);
    EXPECT_NEAR(physics.getVelocityY(), 0.0f, 1e-5f);
}
