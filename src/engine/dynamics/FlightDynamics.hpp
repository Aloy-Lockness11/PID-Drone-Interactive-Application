
#pragma once

#include "engine/physics/ForceTorque2D.hpp"

class FlightDynamics
{
public:
    
    static ForceTorque2D calculateMotorForces(
        float leftThrustNewtons,
        float rightThrustNewtons,
        float armLengthMetres,
        float pitchRadians = 0.0f
    );

};
