#include <assert.h>
#include "../src/geometry.h"

int main(void) {
    const int extents[] = {1080, 1200, 1365, 1920, 2560, 3840};
    int width = 4;
    for (int i = 0; i < 3; ++i) {
        assert(width == 4 + i * 2);
        for (int j = 0; j < 6; ++j) {
            int delta = extents[j] - 2 * sight_origin(extents[j], width) - width;
            assert(delta == 0 || delta == 1);
        }
        width = sight_next(width);
    }
    assert(width == 4);
    return 0;
}
