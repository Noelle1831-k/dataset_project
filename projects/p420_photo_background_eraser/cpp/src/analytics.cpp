#include "app.hpp"

#include <algorithm>

namespace app {

long long coverageBp(long long foreground, long long total) {
    if (total <= 0) {
        return 0;
    }
    return (foreground * 10000) / total;
}

long long meanRowMilli(long long foreground, long long rows) {
    if (rows <= 0) {
        return 0;
    }
    return (foreground * 1000) / rows;
}

int medianOf(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    std::size_t size = values.size();
    std::size_t mid = size / 2;
    if (size % 2 == 1) {
        return values[mid];
    }
    long long pair = static_cast<long long>(values[mid - 1]) + values[mid];
    return static_cast<int>(pair / 2);
}

std::string statsLine(const Canvas &canvas) {
    long long total = canvasArea(canvas);
    long long foreground = countValue(canvas, 1);
    long long background = total - foreground;
    std::vector<int> rows = rowCounts(canvas);
    std::string text = "STATS ";
    text += std::to_string(foreground);
    text += " ";
    text += std::to_string(background);
    text += " ";
    text += std::to_string(total);
    text += " ";
    text += std::to_string(coverageBp(foreground, total));
    text += " ";
    text += std::to_string(meanRowMilli(foreground, static_cast<long long>(rows.size())));
    text += " ";
    text += std::to_string(medianOf(rows));
    return text;
}

}  // namespace app
