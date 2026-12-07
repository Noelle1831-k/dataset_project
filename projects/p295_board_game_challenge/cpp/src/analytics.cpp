#include "app.hpp"

int progressPercent(const Board &board) {
    if (board.placed <= 0) {
        return 0;
    }
    int raw = (board.collected * 100) / board.placed;
    return clampInt(raw, 0, 100);
}

int averageCost(const Board &board) {
    int cells = cellCount(board);
    if (cells <= 0) {
        return 0;
    }
    return totalCost(board) / cells;
}

std::string statusOf(const Board &board) {
    if (missionComplete(board)) {
        return "COMPLETE";
    }
    return "ACTIVE";
}

std::string statsLine(const Board &board) {
    int visited = visitedCount(board);
    int average = averageCost(board);
    int peak = maxCost(board);
    int progress = progressPercent(board);
    std::string status = statusOf(board);
    std::ostringstream out;
    out << "OK STATS turn=" << board.turn
        << " energy=" << board.energy
        << " score=" << board.score
        << " placed=" << board.placed
        << " collected=" << board.collected
        << " visited=" << visited
        << " avgcost=" << average
        << " maxcost=" << peak
        << " progress=" << progress
        << " status=" << status
        << " undos=" << board.undos;
    return out.str();
}
