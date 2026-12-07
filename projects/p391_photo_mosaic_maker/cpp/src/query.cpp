#include "app.hpp"

int coveredTotal(const Canvas &canvas) {
    int total = 0;
    for (int row = 0; row < canvas.height; row += 1) {
        for (int col = 0; col < canvas.width; col += 1) {
            if (canvas.owners[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)] != 0) {
                total += 1;
            }
        }
    }
    return total;
}

std::map<int, int> colorHistogram(const Canvas &canvas) {
    std::map<int, int> histogram;
    for (int row = 0; row < canvas.height; row += 1) {
        for (int col = 0; col < canvas.width; col += 1) {
            int owner = canvas.owners[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
            if (owner != 0) {
                int color = canvas.colors[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
                histogram[color] += 1;
            }
        }
    }
    return histogram;
}

std::map<int, int> tileAreas(const Canvas &canvas) {
    std::map<int, int> areas;
    for (int row = 0; row < canvas.height; row += 1) {
        for (int col = 0; col < canvas.width; col += 1) {
            int owner = canvas.owners[static_cast<std::size_t>(row)][static_cast<std::size_t>(col)];
            if (owner != 0) {
                areas[owner] += 1;
            }
        }
    }
    return areas;
}

int usedTileCount(const Canvas &canvas) {
    return static_cast<int>(tileAreas(canvas).size());
}
