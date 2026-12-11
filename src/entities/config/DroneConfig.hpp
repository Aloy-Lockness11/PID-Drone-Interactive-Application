
#pragma once

struct DroneConfig
{
    // Total drone mass in kilograms
    float massKg = 1.0f;

    // Distance from centre of mass to each motor in metres
    float motorArmLengthMetres = 0.22f;

    // Maximum upward thrust per motor in newtons
    float maxMotorThrustNewtons = 10.0f;

    // Moment of inertia about the pitch axis (kg * m^2)
    float pitchMomentOfInertia = 0.02f;
};
