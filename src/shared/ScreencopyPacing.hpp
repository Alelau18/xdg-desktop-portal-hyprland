#pragma once

#include <cstdint>
#include <optional>

// the wait in ms before the next copy request, from the stream's frame rate and the time the last frame took
// minDelayOverrideMs, when given, replaces the minimum wait
double nextFrameDelayMs(uint32_t framerate, double frameTookMs, std::optional<double> minDelayOverrideMs = std::nullopt);
