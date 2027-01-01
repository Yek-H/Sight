#include <assert.h>
#include <stdio.h>
#include "../src/geometry.h"
#include "../src/marker.h"

// Sample the ellipse and green rectangle independently of the pixel table.
static void check_coverage(void) {
    enum { samples = 256, count = samples * samples };
    assert(SIGHT_WIDTH == 3 && SIGHT_HEIGHT == 5);
    for (int y = 0; y < SIGHT_HEIGHT; ++y) {
        for (int x = 0; x < SIGHT_WIDTH; ++x) {
            int coverage = 0, green = 0;
            for (int j = 0; j < samples; ++j) {
                double dy = (y + (j + 0.5) / samples - 2.5) / 2.5;
                for (int i = 0; i < samples; ++i) {
                    double dx = (x + (i + 0.5) / samples - 1.5) / 1.5;
                    if (dx * dx + dy * dy <= 1.0) ++coverage;
                    if (dx >= -0.5 && dx <= 0.5 && dy >= -0.5 && dy <= 0.5) ++green;
                }
            }
            uint32_t alpha = (uint32_t)((255 * coverage + count / 2) / count);
            uint32_t intensity = (uint32_t)((255 * green + count / 2) / count);
            assert(sight_pixels[y][x] == ((alpha << 24) | (intensity << 8)));
        }
    }
    puts("All 15 pixels match the ellipse and green center.");
}

int main(void) {
    check_coverage();
    const int extents[] = {1080, 1200, 1365, 1920, 2560, 3840};
    for (int j = 0; j < 6; ++j) {
        int extent = extents[j];
        assert(sight_origin(extent, SIGHT_WIDTH) == (extent - 3) / 2);
        assert(sight_origin(extent, SIGHT_HEIGHT) == (extent - 5) / 2);
    }
    return 0;
}
