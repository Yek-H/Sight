#pragma once
#include <stdint.h>

enum { SIGHT_WIDTH = 3, SIGHT_HEIGHT = 5 };

// Top-down, premultiplied BGRA for UpdateLayeredWindow. Alpha covers a
// 3x5 ellipse. Green covers its centered 1.5x2.5 rectangle, keeping the
// same proportions as the 2x2 center of the original 4x4 marker.
static const uint32_t sight_pixels[SIGHT_HEIGHT][SIGHT_WIDTH] = {
    {0x5c000000u, 0xf3000000u, 0x5c000000u},
    {0xdc003000u, 0xff00bf00u, 0xdc003000u},
    {0xfc004000u, 0xff00ff00u, 0xfc004000u},
    {0xdc003000u, 0xff00bf00u, 0xdc003000u},
    {0x5c000000u, 0xf3000000u, 0x5c000000u}
};
