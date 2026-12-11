
#pragma once

#include <algorithm>
#include <cmath>
#include <stdexcept>

#include "config/SimulationTimingConfig.hpp"

class FixedTimestep
{
private:
    double fixedDt;
    double maxFrameTime;
    double accumulator = 0.0;

public:
    explicit FixedTimestep(const SimulationTimingConfig& config)
        : fixedDt(0.0),
          maxFrameTime(config.maxFrameTimeSeconds)
    {
        // Validate configuration before division
        if (config.physicsUpdateHz <= 0 ||
            !std::isfinite(config.maxFrameTimeSeconds) ||
            config.maxFrameTimeSeconds <= 0.0)
        {
            throw std::invalid_argument(
                "Invalid simulation timing configuration"
            );
        }

        fixedDt = 1.0 /
            static_cast<double>(config.physicsUpdateHz);
    }

    void addFrameTime(double elapsedSeconds)
    {
        // Reject negative, NaN and infinite elapsed times
        if (!std::isfinite(elapsedSeconds) ||
            elapsedSeconds < 0.0)
        {
            throw std::invalid_argument(
                "Elapsed time must be finite and non-negative"
            );
        }

        accumulator += std::min(elapsedSeconds, maxFrameTime);
    }

    bool hasPendingStep() const
    {
        return accumulator >= fixedDt;
    }

    void consumeStep()
    {
        if (!hasPendingStep())
        {
            throw std::logic_error(
                "No pending physics step to consume"
            );
        }

        accumulator -= fixedDt;
    }

    double getFixedDt() const
    {
        return fixedDt;
    }


    // Returns the interpolation alpha for the current frame, clamped to [0, 1]
    double getInterpolationAlpha() const
    {
        return std::clamp(
            accumulator / fixedDt,
            0.0,
            1.0
        );
    }

};
