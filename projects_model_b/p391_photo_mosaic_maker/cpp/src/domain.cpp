#include "common.hpp"

using namespace std;

namespace engine {

string modeName(int mode) {
    if (mode == kModeLuma) {
        return "LUMA";
    }
    if (mode == kModeRgb) {
        return "RGB";
    }
    return "MIX";
}

array<int, 3> cellTarget(int cols, int rows, int index) {
    const int r = (index * 37 + cols * 11) % 256;
    const int g = (index * 59 + rows * 7) % 256;
    const int b = (index * 97 + (cols + rows) * 13) % 256;
    return {{r, g, b}};
}

int lumaValue(const array<int, 3>& rgb) {
    return (299 * rgb[0] + 587 * rgb[1] + 114 * rgb[2]) / 1000;
}

int deltaRgb(const array<int, 3>& target, const array<int, 3>& colour) {
    return abs(target[0] - colour[0]) + abs(target[1] - colour[1]) +
           abs(target[2] - colour[2]);
}

int channelFit(const array<int, 3>& target, const array<int, 3>& colour) {
    const int delta = deltaRgb(target, colour);
    const int raw = 10000 - delta * 10000 / kMaxDelta;
    return raw < 0 ? 0 : raw;
}

int lumaFit(const array<int, 3>& target, const array<int, 3>& colour) {
    const int diff = abs(lumaValue(target) - lumaValue(colour));
    const int raw = 10000 - diff * 10000 / 255;
    return raw < 0 ? 0 : raw;
}

int fitBp(int mode, const array<int, 3>& target,
          const array<int, 3>& colour) {
    if (mode == kModeLuma) {
        return lumaFit(target, colour);
    }
    if (mode == kModeMix) {
        return (lumaFit(target, colour) + channelFit(target, colour)) / 2;
    }
    return channelFit(target, colour);
}

bool validGrid(int cols, int rows) {
    return cols >= 1 && cols <= kMaxSide && rows >= 1 && rows <= kMaxSide &&
           cols * rows <= kMaxCells;
}

array<int, 3> Tile::rgb() const {
    return {{r, g, b}};
}

int Mosaic::count() const {
    return cols * rows;
}

}  // namespace engine
