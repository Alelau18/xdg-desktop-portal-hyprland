#include "ScreencopyPacing.hpp"

#include <algorithm>

double nextFrameDelayMs(uint32_t framerate, double frameTookMs) {
    // like the negotiated rate, a frame rate is at least 1
    const double FRAMERATE = std::max(1U, framerate);

    // wait at least half a frame (never more than 6ms)
    return std::clamp(1000.0 / FRAMERATE - frameTookMs - 1.0 /* safezone */, std::min(6.0, 500.0 / FRAMERATE), 1000.0);
}
