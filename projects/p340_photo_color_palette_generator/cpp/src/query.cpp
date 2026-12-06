#include "app.hpp"

int redOf(int packed) {
    return channelOf(packed, 16);
}

int greenOf(int packed) {
    return channelOf(packed, 8);
}

int blueOf(int packed) {
    return channelOf(packed, 0);
}

int binId(int packed) {
    return (redOf(packed) >> 4) * 256 + (greenOf(packed) >> 4) * 16 + (blueOf(packed) >> 4);
}

int occupiedBins(const std::vector<int> &colors) {
    std::vector<char> seen(BIN_COUNT, 0);
    int total = 0;
    for (size_t i = 0; i < colors.size(); i += 1) {
        int key = binId(colors[i]);
        if (!seen[key]) {
            seen[key] = 1;
            total += 1;
        }
    }
    return total;
}

int luminance(int packed) {
    return (299 * redOf(packed) + 587 * greenOf(packed) + 114 * blueOf(packed)) / 1000;
}

std::vector<int> iterColors(const Image &image) {
    std::vector<int> colors;
    colors.reserve(image.cells.size());
    for (size_t i = 0; i < image.cells.size(); i += 1) {
        if (image.cells[i] != UNSET) {
            colors.push_back(image.cells[i]);
        }
    }
    return colors;
}

int distinctCount(const std::vector<int> &colors) {
    std::vector<char> seen(16777216, 0);
    int total = 0;
    for (size_t i = 0; i < colors.size(); i += 1) {
        int key = colors[i];
        if (!seen[key]) {
            seen[key] = 1;
            total += 1;
        }
    }
    return total;
}

std::vector<long long> channelTotals(const std::vector<int> &colors) {
    std::vector<long long> sums(3, 0);
    for (size_t i = 0; i < colors.size(); i += 1) {
        sums[0] += redOf(colors[i]);
        sums[1] += greenOf(colors[i]);
        sums[2] += blueOf(colors[i]);
    }
    return sums;
}

std::pair<int, int> luminanceRange(const std::vector<int> &colors) {
    if (colors.empty()) {
        return std::make_pair(-1, -1);
    }
    int low = luminance(colors[0]);
    int high = low;
    for (size_t i = 1; i < colors.size(); i += 1) {
        int level = luminance(colors[i]);
        if (level < low) {
            low = level;
        }
        if (level > high) {
            high = level;
        }
    }
    return std::make_pair(low, high);
}

std::vector<int> rectScan(const Image &image, int x0, int y0, int x1, int y1) {
    std::vector<int> found;
    for (int y = y0; y <= y1; y += 1) {
        for (int x = x0; x <= x1; x += 1) {
            if (inBounds(image, x, y)) {
                int value = image.cells[cellIndex(image, x, y)];
                if (value != UNSET) {
                    found.push_back(value);
                }
            }
        }
    }
    return found;
}

bool colorInRange(int packed, const int *bounds) {
    if (redOf(packed) < bounds[0] || redOf(packed) > bounds[1]) {
        return false;
    }
    if (greenOf(packed) < bounds[2] || greenOf(packed) > bounds[3]) {
        return false;
    }
    if (blueOf(packed) < bounds[4] || blueOf(packed) > bounds[5]) {
        return false;
    }
    return true;
}
