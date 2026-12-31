#include <assert.h>
#include "../src/geometry.h"

#include <stdio.h>
#include "../src/marker.h"

// Independently sample each pixel to catch both a square and a hard cross.
static void check_coverage(void) {
    enum { samples = 256, count = samples * samples, radius = 4 * samples };
    assert(SIGHT_SIZE == 4);
    for (int y = 0; y < SIGHT_SIZE; ++y) {
        for (int x = 0; x < SIGHT_SIZE; ++x) {
            int hits = 0;
            for (int j = 0; j < samples; ++j) {
                int dy = 2 * (y * samples + j) + 1 - radius;
                for (int i = 0; i < samples; ++i) {
                    int dx = 2 * (x * samples + i) + 1 - radius;
                    if (dx * dx + dy * dy <= radius * radius) ++hits;
                }
            }
            uint32_t alpha = (uint32_t)((255 * hits + count / 2) / count);
            uint32_t rgb = hits == count ? 0x00ff00u : 0u;
            assert(sight_pixels[y][x] == ((alpha << 24) | rgb));
        }
    }
    puts("All 16 pixels match circle coverage and center color.");
}

int main(void) {
    check_coverage();
    const int extents[] = {1080, 1200, 1365, 1920, 2560, 3840};
    for (int j = 0; j < 6; ++j) {
        int delta = extents[j] - 2 * sight_origin(extents[j], 4) - 4;
        assert(delta == 0 || delta == 1);
    }
    return 0;
}
