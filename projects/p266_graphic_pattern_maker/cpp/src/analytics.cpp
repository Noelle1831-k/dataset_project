#include "app.hpp"

Stats summarize(const Canvas &canvas) {
    Stats stats;
    stats.filled = 0;
    stats.total = 0;
    for (size_t i = 0; i < canvas.cells.size(); i += 1) {
        int value = canvas.cells[i];
        if (value != 0) {
            stats.filled += 1;
            stats.total += value;
        }
    }
    stats.empty = static_cast<long long>(canvas.cells.size()) - stats.filled;
    if (stats.filled > 0) {
        stats.mean = stats.total / stats.filled;
    } else {
        stats.mean = 0;
    }
    std::map<int, int> counts;
    histogram(canvas, counts);
    stats.colors = static_cast<long long>(counts.size());
    return stats;
}

std::vector<std::string> renderGrid(const Canvas &canvas) {
    std::vector<std::string> lines;
    for (int y = 0; y < canvas.height; y += 1) {
        std::string row;
        for (int x = 0; x < canvas.width; x += 1) {
            row += std::to_string(canvas.get(x, y));
        }
        lines.push_back(row);
    }
    return lines;
}

std::vector<std::string> statsLines(const Canvas *canvas) {
    std::vector<std::string> lines;
    if (canvas == nullptr) {
        lines.push_back("ERR NOINIT");
        return lines;
    }
    Stats stats = summarize(*canvas);
    std::string header = "STATS filled=" + std::to_string(stats.filled) +
                         " empty=" + std::to_string(stats.empty) +
                         " colors=" + std::to_string(stats.colors) +
                         " sum=" + std::to_string(stats.total) +
                         " mean=" + std::to_string(stats.mean);
    lines.push_back(header);
    std::map<int, int> counts;
    histogram(*canvas, counts);
    lines.push_back(rankLine(counts));
    lines.push_back("GRID");
    std::vector<std::string> grid = renderGrid(*canvas);
    for (size_t i = 0; i < grid.size(); i += 1) {
        lines.push_back(grid[i]);
    }
    return lines;
}
