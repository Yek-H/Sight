#pragma once

// Physical pixels. Leave one black pixel on each side of the green center.
static inline int sight_next(int width) {
    return width == 8 ? 4 : width + 2;
}

static inline int sight_origin(int extent, int width) {
    return (extent - width) / 2;
}
