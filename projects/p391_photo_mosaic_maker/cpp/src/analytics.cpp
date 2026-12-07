#include "app.hpp"

Stats summarize(const Canvas &canvas) {
    Stats data{};
    data.cells = canvas.cellCount();
    data.covered = coveredTotal(canvas);
    data.coverageBp = data.cells > 0 ? (10000 * data.covered) / data.cells : 0;
    std::map<int, int> histogram = colorHistogram(canvas);
    int totalColor = 0;
    for (std::map<int, int>::const_iterator it = histogram.begin(); it != histogram.end(); ++it) {
        totalColor += it->first * it->second;
    }
    data.meanColor = data.covered > 0 ? totalColor / data.covered : 0;
    data.medianColor = 0;
    if (data.covered > 0) {
        int target = (data.covered - 1) / 2;
        int accumulated = 0;
        for (std::map<int, int>::const_iterator it = histogram.begin(); it != histogram.end(); ++it) {
            accumulated += it->second;
            if (accumulated > target) {
                data.medianColor = it->first;
                break;
            }
        }
    }
    data.dominantColor = 0;
    int dominantCount = -1;
    for (std::map<int, int>::const_iterator it = histogram.begin(); it != histogram.end(); ++it) {
        if (it->second > dominantCount) {
            dominantCount = it->second;
            data.dominantColor = it->first;
        }
    }
    data.tiles = usedTileCount(canvas);
    data.style = canvas.style;
    return data;
}

std::vector<std::string> commandStats(Engine &state, const std::vector<std::string> &args) {
    if (!state.hasCanvas()) {
        return {"ERR NO_CANVAS"};
    }
    if (!args.empty()) {
        return {"ERR SYNTAX"};
    }
    Stats data = summarize(state.getCanvas());
    return {"OK STATS cells=" + std::to_string(data.cells) + " covered=" + std::to_string(data.covered) +
        " coverage_bp=" + std::to_string(data.coverageBp) + " tiles=" + std::to_string(data.tiles) +
        " mean_color=" + std::to_string(data.meanColor) + " median_color=" + std::to_string(data.medianColor) +
        " dominant_color=" + std::to_string(data.dominantColor) + " style=" + std::to_string(data.style)};
}
