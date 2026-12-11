
#pragma once

struct ForceTorque2D
{
    // Force along the horizontal axis (N)
    float forceXNewtons = 0.0f;

    // Force along the vertical axis (N)
    float forceYNewtons = 0.0f;

    // Torque around the Z axis (N*m)
    float torqueNewtonMetres = 0.0f;
};
