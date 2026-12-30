#include <assert.h>
#include "../src/geometry.h"

int main(void) {
    const int extents[] = {1080, 1200, 1365, 1920, 2560, 3840};
    for (int j = 0; j < 6; ++j) {
        int delta = extents[j] - 2 * sight_origin(extents[j], 4) - 4;
        assert(delta == 0 || delta == 1);
    }
    return 0;
}
