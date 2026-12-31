#pragma once
#include <stdint.h>

enum { SIGHT_SIZE = 4 };

// Top-down, premultiplied BGRA for UpdateLayeredWindow. For a circle of
// radius 2, the area within a side pixel is pi/3 + sqrt(3)/2 - 1.
// Each corner covers the remainder of its quadrant (pi - 1 - 2*side).
// Round coverage to 8-bit alpha and keep the 2x2 green center opaque.
static const uint32_t sight_pixels[SIGHT_SIZE][SIGHT_SIZE] = {
    {0x50000000u, 0xe9000000u, 0xe9000000u, 0x50000000u},
    {0xe9000000u, 0xff00ff00u, 0xff00ff00u, 0xe9000000u},
    {0xe9000000u, 0xff00ff00u, 0xff00ff00u, 0xe9000000u},
    {0x50000000u, 0xe9000000u, 0xe9000000u, 0x50000000u}
};
