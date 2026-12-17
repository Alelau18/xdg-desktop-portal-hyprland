#include "shared/ScreencopyPacing.hpp"

#include <gtest/gtest.h>

// 8.34ms is one refresh of a 119.88Hz output

TEST(ScreencopyPacing, onTimeFrameAt60) {
    // 16.67 - 8.34 - 1
    EXPECT_NEAR(nextFrameDelayMs(60, 8.34), 7.327, 0.001);
}

TEST(ScreencopyPacing, lateFrameAt60WaitsTheMinimum) {
    EXPECT_DOUBLE_EQ(nextFrameDelayMs(60, 16.68), 6.0);
}

TEST(ScreencopyPacing, halfFrameMinimumAt120) {
    EXPECT_NEAR(nextFrameDelayMs(120, 8.34), 4.167, 0.001);
    EXPECT_NEAR(nextFrameDelayMs(120, 16.68), 4.167, 0.001);
}

TEST(ScreencopyPacing, sixMsMinimumAt83AndBelow) {
    for (const uint32_t FRAMERATE : {1U, 30U, 60U, 83U}) {
        EXPECT_DOUBLE_EQ(nextFrameDelayMs(FRAMERATE, 1000.0), 6.0) << FRAMERATE << " fps";
    }

    // 84 is the first rate whose half frame is under 6ms
    EXPECT_NEAR(nextFrameDelayMs(84, 1000.0), 5.952, 0.001);
}

TEST(ScreencopyPacing, longWaitPassesThrough) {
    // 33.33 - 2 - 1
    EXPECT_NEAR(nextFrameDelayMs(30, 2.0), 30.333, 0.001);
}

TEST(ScreencopyPacing, waitIsCappedAt1000ms) {
    // the frame time comes from system_clock, which can step back
    EXPECT_DOUBLE_EQ(nextFrameDelayMs(1, -100.0), 1000.0);
}

TEST(ScreencopyPacing, zeroFramerateCountsAsOne) {
    EXPECT_DOUBLE_EQ(nextFrameDelayMs(0, 10.0), nextFrameDelayMs(1, 10.0));
}

TEST(ScreencopyPacing, overrideReplacesTheMinimum) {
    EXPECT_DOUBLE_EQ(nextFrameDelayMs(120, 8.34, 2.0), 2.0);
    EXPECT_DOUBLE_EQ(nextFrameDelayMs(60, 16.68, 4.5), 4.5);

    // a longer wait still wins
    EXPECT_NEAR(nextFrameDelayMs(30, 2.0, 0.5), 30.333, 0.001);
}
