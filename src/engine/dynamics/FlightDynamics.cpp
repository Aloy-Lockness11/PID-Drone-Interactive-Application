
#include "engine/dynamics/FlightDynamics.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

ForceTorque2D FlightDynamics::calculateMotorForces(
    float leftThrustNewtons,
    float rightThrustNewtons,
    float armLengthMetres,
    float pitchRadians)
{
    // Reject invalid inputs
    if (!std::isfinite(leftThrustNewtons) ||
        !std::isfinite(rightThrustNewtons) ||
        !std::isfinite(armLengthMetres) ||
        !std::isfinite(pitchRadians) ||
        leftThrustNewtons < 0.0f ||
        rightThrustNewtons < 0.0f ||
        armLengthMetres <= 0.0f)
    {
        throw std::invalid_argument(
            "Invalid motor thrust or arm length"
        );
    }

    // Calculate in double precision to avoid
    // overflowing intermediate float operations
    const double totalThrust =
        static_cast<double>(leftThrustNewtons) +
        static_cast<double>(rightThrustNewtons);

    const double pitchTorque =
        (static_cast<double>(rightThrustNewtons) -
         static_cast<double>(leftThrustNewtons)) *
        static_cast<double>(armLengthMetres);


    const double forceX =
        -totalThrust * std::sin(
            static_cast<double>(pitchRadians)
        );

    const double forceY =
        totalThrust * std::cos(
            static_cast<double>(pitchRadians)
        );

    
    
    const double maxFloat =
        std::numeric_limits<float>::max();

    // Check that results fit into our float-based engine
    if (!std::isfinite(forceX) ||
        !std::isfinite(forceY) ||
        !std::isfinite(pitchTorque) ||
        std::abs(forceX) > maxFloat ||
        std::abs(forceY) > maxFloat ||
        std::abs(pitchTorque) > maxFloat)
    {
        throw std::invalid_argument(
            "Calculated force or torque exceeds float range"
        );
    }


    ForceTorque2D result;

    // Populate the result structure with the calculated forces and torque
    result.forceXNewtons =
        static_cast<float>(forceX);

    result.forceYNewtons =
        static_cast<float>(forceY);

    result.torqueNewtonMetres =
        static_cast<float>(pitchTorque);

    return result;

}
