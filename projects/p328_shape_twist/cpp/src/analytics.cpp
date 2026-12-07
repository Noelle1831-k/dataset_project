#include "app.hpp"

#include <string>

using namespace std;

namespace app {

Stats computeStats(const Engine &engine) {
    Stats stats;
    stats.pieces = static_cast<int>(engine.pieces.size());
    stats.placed = 0;
    stats.sCount = 0;
    stats.tCount = 0;
    stats.cCount = 0;
    int cellSum = 0;
    for (size_t index = 0; index < engine.pieces.size(); index += 1) {
        const Piece &piece = engine.pieces[index];
        if (piece.kind == "S") {
            stats.sCount += 1;
        } else if (piece.kind == "T") {
            stats.tCount += 1;
        } else if (piece.kind == "C") {
            stats.cCount += 1;
        }
        cellSum += static_cast<int>(piece.cells.size());
        if (piece.placed) {
            stats.placed += 1;
        }
    }
    stats.remaining = stats.pieces - stats.placed;
    stats.target = targetCount(engine);
    stats.covered = coveredCount(engine);
    stats.coverage = 0;
    if (stats.target > 0) {
        stats.coverage = stats.covered * 10000 / stats.target;
    }
    stats.history = historyDepth(engine);
    stats.meanCells = 0;
    if (stats.pieces > 0) {
        stats.meanCells = cellSum / stats.pieces;
    }
    return stats;
}

string formatStats(const Stats &stats) {
    string text = "STATS pieces=" + to_string(stats.pieces);
    text += " placed=" + to_string(stats.placed);
    text += " remaining=" + to_string(stats.remaining);
    text += " target=" + to_string(stats.target);
    text += " covered=" + to_string(stats.covered);
    text += " coverage=" + to_string(stats.coverage);
    text += " history=" + to_string(stats.history);
    text += " S=" + to_string(stats.sCount);
    text += " T=" + to_string(stats.tCount);
    text += " C=" + to_string(stats.cCount);
    text += " mean_cells=" + to_string(stats.meanCells);
    return text;
}

}  // namespace app
