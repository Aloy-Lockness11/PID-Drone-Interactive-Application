
#include "engine/dynamics/FlightDynamics.hpp"

#include <cmath>
#include <limits>
#include <stdexcept>

ForceTorque2D FlightDynamics::calculateMotorForces(
    float leftThrustNewtons,
    float rightThrustNewtons,
    float armLengthMetres)
{
    // Reject invalid inputs
    if (!std::isfinite(leftThrustNewtons) ||
        !std::isfinite(rightThrustNewtons) ||
        !std::isfinite(armLengthMetres) ||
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

    // Check that results fit into our float-based engine
    if (totalThrust > std::numeric_limits<float>::max() ||
        !std::isfinite(pitchTorque) ||
        std::abs(pitchTorque) >
            std::numeric_limits<float>::max())
    {
        throw std::invalid_argument(
            "Calculated force or torque exceeds float range"
        );
    }

    ForceTorque2D result;

    // Assumes the drone is level (pitch = 0)
    result.forceXNewtons = 0.0f;
    result.forceYNewtons = static_cast<float>(totalThrust);
    result.torqueNewtonMetres = static_cast<float>(pitchTorque);

    return result;
}
