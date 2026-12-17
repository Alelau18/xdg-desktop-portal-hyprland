#pragma once

#include <cstdint>

// the wait in ms before the next copy request, from the stream's frame rate and the time the last frame took
double nextFrameDelayMs(uint32_t framerate, double frameTookMs);
